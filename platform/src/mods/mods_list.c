#include "lom_system.h"
#include "mods_list.h"
#include "mods_refuse.h"
#include "lom_mods.h"
#include "mods_sha256.h"
#include <SDL3/SDL.h>
#include <monocypher-ed25519.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { SIGNATURE_LINE = 10 + 128 };

static int hex_bytes(const char *s, uint8_t *out, size_t n)
{
    for (size_t i = 0; i < 2 * n; i++) {
        char c = s[i];
        int v = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1;
        if (v < 0) return 0;
        out[i / 2] = (uint8_t)(i % 2 ? out[i / 2] | v : v << 4);
    }
    return 1;
}

static int number(const char *s, uint64_t *out)
{
    uint64_t v = 0;
    if (!*s) return 0;
    for (; *s; s++) {
        if (*s < '0' || *s > '9' || v > (1ull << 40)) return 0;
        v = v * 10 + (uint64_t)(*s - '0');
    }
    *out = v;
    return 1;
}

static int plain_address(const char *url)
{
    for (const char *c = url; *c; c++)
        if ((unsigned char)*c <= 32 || (unsigned char)*c >= 127 || strchr("\"'\\<>{}|^`", *c)) return 0;
    return 1;
}

/* Only an address that cannot be read as an option or reach anything but the web. */
int lom_list_url_ok(const char *url)
{
    int ok = !strncmp(url, "https://", 8) && url[8] && url[8] != '/';
#ifdef LOM_MODS_TEST_LIST
    if (!strncmp(url, "http://127.0.0.1:", 17)) ok = 1;
#endif
    return ok && plain_address(url);
}

/* A mod's own site is only opened in the browser when asked, and some have no https. */
static int site_ok(const char *url)
{
    const char *host = !strncmp(url, "https://", 8) ? url + 8 : !strncmp(url, "http://", 7) ? url + 7 : "";
    return host[0] && host[0] != '/' && plain_address(url);
}

static int take(char *to, size_t cap, const char *value)
{
    if (strlen(value) >= cap) return 0;
    strcpy(to, value);
    return 1;
}

static int field(lom_list_entry *e, const char *key, const char *value)
{
    if (!strcmp(key, "name")) return take(e->name, sizeof e->name, value);
    if (!strcmp(key, "author")) return take(e->author, sizeof e->author, value);
    if (!strcmp(key, "credit")) return take(e->credit, sizeof e->credit, value);
    if (!strcmp(key, "site")) return take(e->site, sizeof e->site, value) && site_ok(value);
    if (!strcmp(key, "version")) return take(e->version, sizeof e->version, value);
    if (!strcmp(key, "min_openlom")) return take(e->min_openlom, sizeof e->min_openlom, value);
    if (!strcmp(key, "url")) return take(e->url, sizeof e->url, value) && lom_list_url_ok(value);
    if (!strcmp(key, "size")) return number(value, &e->size);
    if (!strcmp(key, "installed_size")) return number(value, &e->installed_size);
    if (!strcmp(key, "sha256")) return strlen(value) == 64 && hex_bytes(value, e->sha256, 32);
    return 1;
}

static int complete(const lom_list_entry *e)
{
    static const uint8_t none[32];
    return e->name[0] && e->version[0] && e->url[0] && e->size && memcmp(e->sha256, none, 32);
}

int lom_list_read(const char *text, size_t len, const uint8_t key[32], lom_list *out, char *why, size_t n)
{
    static const char bad[] = "The mod list is not one openlom can trust";
    uint8_t signature[64];
    memset(out, 0, sizeof *out);
    if (len > LOM_LIST_BYTES || len < SIGNATURE_LINE + 1 || text[len - 1] != '\n') return lom_refuse(why, n, bad);
    size_t body = len - 1 - SIGNATURE_LINE;
    if (strncmp(text + body, "signature ", 10) || !hex_bytes(text + body + 10, signature, 64) || (body && text[body - 1] != '\n') ||
        crypto_ed25519_check(signature, key, (const uint8_t *)text, body))
        return lom_refuse(why, n, bad);

    char *copy = malloc(body + 1);
    if (!copy) return lom_refuse(why, n, "Not enough memory");
    memcpy(copy, text, body);
    copy[body] = 0;
    lom_list_entry *e = NULL;
    int ok = strlen(copy) == body, line_number = 0;
    for (char *line = copy, *next; ok && *line; line = next, line_number++) {
        next = line + strcspn(line, "\n");
        if (*next) *next++ = 0;
        char *value = line + strcspn(line, " ");
        if (*value) *value++ = 0;
        if (!line_number) ok = !strcmp(line, "openlom-mods") && !strcmp(value, "1");
        else if (!e && !strcmp(line, "serial")) ok = number(value, &out->serial);
        else if (!strcmp(line, "mod")) {
            ok = !e && out->count < LOM_LIST_MAX && lom_mod_id_ok(value) && lom_mod_name_ok(value);
            for (int i = 0; ok && i < out->count; i++) ok = SDL_strcasecmp(out->mods[i].id, value) != 0;
            if (ok) e = &out->mods[out->count], strcpy(e->id, value);
        } else if (!strcmp(line, "end")) {
            ok = e && complete(e);
            out->count += ok;
            e = NULL;
        } else if (e) {
            ok = field(e, line, value);
        }
    }
    free(copy);
    if (!ok || e || !out->serial) {
        memset(out, 0, sizeof *out);
        return lom_refuse(why, n, "The mod list cannot be read. A newer openlom may be needed");
    }
    return 1;
}

int lom_list_fresh(const char *mods, const lom_list *list, char *why, size_t n)
{
    char path[LOM_PATH_N], text[32];
    if (snprintf(path, sizeof path, "%s/.list-serial", mods) >= (int)sizeof path) return lom_refuse(why, n, "The mods folder path is too long");
    size_t len = 0;
    char *old = SDL_LoadFile(path, &len);
    uint64_t seen = old ? SDL_strtoull(old, NULL, 10) : 0;
    SDL_free(old);
    if (list->serial < seen) return lom_refuse(why, n, "The mod list is older than one seen before");
    int size = snprintf(text, sizeof text, "%llu\n", (unsigned long long)list->serial);
    if (list->serial > seen && SDL_CreateDirectory(mods)) SDL_SaveFile(path, text, (size_t)size);
    return 1;
}

int lom_list_newer(const char *a, const char *b)
{
    while (*a || *b) {
        char *end_a, *end_b;
        unsigned long x = SDL_strtoul(a, &end_a, 10), y = SDL_strtoul(b, &end_b, 10);
        if (x != y) return x > y;
        if (end_a == a && end_b == b) return SDL_strcmp(a, b) > 0;
        a = end_a + (*end_a == '.');
        b = end_b + (*end_b == '.');
    }
    return 0;
}

void lom_list_installed(const char *mods, const char *id, char *version, size_t n)
{
    static const char *const places[] = {".update-", ""};
    version[0] = 0;
    for (int i = 0; i < 2 && !version[0]; i++) {
        char path[LOM_PATH_N];
        size_t len = 0;
        if (snprintf(path, sizeof path, "%s/%s%s/mod.ini", mods, places[i], id) >= (int)sizeof path) return;
        char *text = SDL_LoadFile(path, &len);
        lom_mod *mod = text ? malloc(sizeof *mod) : NULL;
        if (mod) {
            lom_mod_parse(text, len, NULL, mod);
            snprintf(version, n, "%s", mod->version);
        }
        free(mod);
        SDL_free(text);
    }
}

struct lom_get {
    SDL_Process *process;
    char to[LOM_PATH_N];
    uint64_t limit;
};

static uint64_t size_of(const char *path)
{
    SDL_PathInfo info;
    return SDL_GetPathInfo(path, &info) && info.type == SDL_PATHTYPE_FILE ? info.size : 0;
}

static const char *curl_path(void)
{
    static char path[LOM_PATH_N];
    return lom_curl_path(path, sizeof path) ? path : NULL;
}

lom_get *lom_get_start(const char *url, const char *to, uint64_t limit, char *why, size_t n)
{
    static const char no_curl[] = "openlom needs curl to download. Use Add mod instead";
    lom_get *g = calloc(1, sizeof *g);
    const char *curl = curl_path();
    if (!g || !curl || !lom_list_url_ok(url) || snprintf(g->to, sizeof g->to, "%s", to) >= (int)sizeof g->to) {
        lom_refuse(why, n, "Cannot download that");
        free(g);
        return NULL;
    }
    g->limit = limit;
    char most[24];
    snprintf(most, sizeof most, "%llu", (unsigned long long)limit);
    const char *protocols = !strncmp(url, "https:", 6) ? "=https" : "=http";
    const char *args[] = {curl, "-q", "--silent", "--fail", "--location", "--proto", protocols, "--proto-redir", protocols,
                          "--connect-timeout", "20", "--speed-limit", "1", "--speed-time", "60", "--max-filesize", most,
                          "--continue-at", "-", "--output", g->to, "--url", url, NULL};
    SDL_PropertiesID props = SDL_CreateProperties();
    SDL_SetPointerProperty(props, SDL_PROP_PROCESS_CREATE_ARGS_POINTER, (void *)args);
    SDL_SetNumberProperty(props, SDL_PROP_PROCESS_CREATE_STDIN_NUMBER, SDL_PROCESS_STDIO_NULL);
    SDL_SetNumberProperty(props, SDL_PROP_PROCESS_CREATE_STDOUT_NUMBER, SDL_PROCESS_STDIO_NULL);
    SDL_SetNumberProperty(props, SDL_PROP_PROCESS_CREATE_STDERR_NUMBER, SDL_PROCESS_STDIO_NULL);
    SDL_SetBooleanProperty(props, SDL_PROP_PROCESS_CREATE_BACKGROUND_BOOLEAN, false);
    g->process = SDL_CreateProcessWithProperties(props);
    SDL_DestroyProperties(props);
    if (!g->process) {
        SDL_Log("mods: cannot start curl: %s", SDL_GetError());
        lom_refuse(why, n, no_curl);
        free(g);
        return NULL;
    }
    return g;
}

int lom_get_poll(lom_get *g, uint64_t *have, char *why, size_t n)
{
    int code = 0;
    *have = size_of(g->to);
    if (*have > g->limit) {
        lom_get_end(g);
        SDL_RemovePath(g->to);
        lom_refuse(why, n, "The download is larger than the list says");
        return -1;
    }
    if (!g->process) return -1;
    if (!SDL_WaitProcess(g->process, false, &code)) return 0;
    *have = size_of(g->to);
    SDL_DestroyProcess(g->process);
    g->process = NULL;
    if (!code) return 1;
    SDL_Log("mods: curl ended with %d", code);
    lom_refuse(why, n, code == 6 || code == 7 || code == 28 ? "Could not reach it. Check your internet connection"
                   : "The download failed. Press Install to go on");
    return -1;
}

void lom_get_end(lom_get *g)
{
    if (!g) return;
    if (g->process) {
        int code;
        SDL_KillProcess(g->process, true);
        SDL_WaitProcess(g->process, true, &code);
        SDL_DestroyProcess(g->process);
        g->process = NULL;
    }
}

int lom_list_part(const char *mods, const lom_list_entry *e, char *out, size_t n)
{
    char folder[LOM_PATH_N];
    if (snprintf(folder, sizeof folder, "%s/.download", mods) >= (int)sizeof folder || !SDL_CreateDirectory(folder)) return 0;
    return snprintf(out, n, "%s/%s-%02x%02x%02x%02x.part", folder, e->id, e->sha256[0], e->sha256[1], e->sha256[2], e->sha256[3]) < (int)n;
}

uint64_t lom_list_free_space(const char *folder) { return lom_free_space(folder); }

static int matches(const char *path, const uint8_t sha[32], uint64_t size)
{
    uint8_t got[32], block[16384];
    lom_sha256 s;
    size_t k;
    uint64_t total = 0;
    SDL_IOStream *io = SDL_IOFromFile(path, "rb");
    if (!io) return 0;
    lom_sha256_init(&s);
    while ((k = SDL_ReadIO(io, block, sizeof block)) > 0 && total <= size) {
        lom_sha256_add(&s, block, k);
        total += k;
    }
    SDL_CloseIO(io);
    lom_sha256_end(&s, got);
    return total == size && !memcmp(got, sha, 32);
}

int lom_list_install(const char *mods, const lom_list_entry *e, const char *part, int in_use, char *why, size_t n)
{
    char file[LOM_PATH_N];
    why[0] = 0;
    if (!matches(part, e->sha256, e->size)) {
        SDL_RemovePath(part);
        return lom_refuse(why, n, "The download was damaged. Press Install to try again");
    }
    if (snprintf(file, sizeof file, "%s.lompack", part) >= (int)sizeof file || !SDL_RenamePath(part, file))
        return lom_refuse(why, n, "Cannot keep the download. Is the folder read only?");
    int did = lom_mods_add_listed(mods, file, e->id, e->version, in_use, why, n);
    /* A refusal keeps the download, so that putting the cause right does not cost it again. */
    if (did) SDL_RemovePath(file);
    else SDL_RenamePath(file, part);
    return did == LOM_ADD_NEW ? LOM_LIST_ADDED : did == LOM_ADD_SWAPPED ? LOM_LIST_UPDATED : did ? LOM_LIST_AT_RESTART : 0;
}
