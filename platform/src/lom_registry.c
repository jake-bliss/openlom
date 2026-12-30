#include "lom_files_internal.h"
#include "lom_platform.h"
#include <SDL3/SDL.h>

struct reg_val {
    char *name;
    uint32_t type, len;
    uint8_t *data;
};

struct reg_key {
    char *path;
    struct reg_val *v;
    int n, cap;
};

static struct {
    SDL_AtomicInt state;
    char store[PATH_MAX_LOM];
    struct reg_key *k;
    int n, cap;
} R;

struct lom_regkey {
    char path[512];
};

void lom_reg_set_store(const char *path)
{
    SDL_strlcpy(R.store, path ? path : "", sizeof R.store);
}

static const char *root_name(uint32_t root)
{
    switch (root) {
    case LOM_REG_ROOT_CLASSES: return "HKCR";
    case LOM_REG_ROOT_USER: return "HKCU";
    case LOM_REG_ROOT_MACHINE: return "HKLM";
    }
    return NULL;
}

static void canon(const char *in, char *out, size_t n)
{
    size_t o = 0;
    for (const char *p = in; *p && o + 1 < n; p++) {
        char c = *p == '/' ? '\\' : *p;
        if (c == '\\' && (o == 0 || out[o - 1] == '\\')) continue;
        out[o++] = c;
    }
    while (o && out[o - 1] == '\\') o--;
    out[o] = 0;
}

static bool root_prefix(char *s)
{
    static const struct { const char *a, *b; } m[] = {
        {"HKEY_LOCAL_MACHINE", "HKLM"}, {"HKEY_CURRENT_USER", "HKCU"}, {"HKEY_CLASSES_ROOT", "HKCR"},
        {"HKLM", "HKLM"}, {"HKCU", "HKCU"}, {"HKCR", "HKCR"}};
    for (size_t i = 0; i < sizeof m / sizeof *m; i++) {
        size_t l = SDL_strlen(m[i].a);
        if (SDL_strncasecmp(s, m[i].a, l) == 0 && (!s[l] || s[l] == '\\')) {
            char tmp[512];
            SDL_snprintf(tmp, sizeof tmp, "%s%s", m[i].b, s + l);
            SDL_strlcpy(s, tmp, 512);
            return true;
        }
    }
    return false;
}

static struct reg_key *key_add(const char *path)
{
    for (int i = 0; i < R.n; i++)
        if (!SDL_strcasecmp(R.k[i].path, path)) return &R.k[i];
    if (R.n == R.cap) {
        int nc = R.cap ? R.cap * 2 : 8;
        void *np = SDL_realloc(R.k, (size_t)nc * sizeof *R.k);
        if (!np) return NULL;
        R.k = np;
        R.cap = nc;
    }
    struct reg_key *k = &R.k[R.n++];
    SDL_memset(k, 0, sizeof *k);
    k->path = SDL_strdup(path);
    return k;
}

static void val_add(struct reg_key *k, const char *name, uint32_t type, const void *data, uint32_t len)
{
    if (k->n == k->cap) {
        int nc = k->cap ? k->cap * 2 : 4;
        void *np = SDL_realloc(k->v, (size_t)nc * sizeof *k->v);
        if (!np) return;
        k->v = np;
        k->cap = nc;
    }
    struct reg_val *v = &k->v[k->n++];
    v->name = SDL_strdup(name);
    v->type = type;
    v->len = len;
    v->data = SDL_malloc(len ? len : 1);
    if (len) SDL_memcpy(v->data, data, len);
}

static char *trim(char *s)
{
    while (*s == ' ' || *s == '\t') s++;
    size_t l = SDL_strlen(s);
    while (l && (s[l - 1] == ' ' || s[l - 1] == '\t' || s[l - 1] == '\r' || s[l - 1] == '\n')) s[--l] = 0;
    return s;
}

static int hexv(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static void parse_store(char *text)
{
    struct reg_key *cur = NULL;
    for (char *line = text, *next; line && *line; line = next) {
        next = SDL_strchr(line, '\n');
        if (next) *next++ = 0;
        char *s = trim(line);
        if (!*s || *s == ';' || *s == '#') continue;
        if (*s == '[') {
            char *e = SDL_strchr(s, ']');
            cur = NULL;
            if (!e) continue;
            *e = 0;
            char path[512];
            canon(s + 1, path, sizeof path);
            if (root_prefix(path)) cur = key_add(path);
            continue;
        }
        if (!cur) continue;
        char *eq = SDL_strchr(s, '=');
        if (!eq) continue;
        *eq = 0;
        char *name = trim(s), *val = trim(eq + 1);
        if (!SDL_strcmp(name, "@")) name = (char *)"";
        if (!SDL_strncmp(val, "dword:", 6)) {
            uint32_t d = (uint32_t)SDL_strtoul(val + 6, NULL, 16);
            val_add(cur, name, LOM_REG_DWORD, &d, 4);
        } else if (!SDL_strncmp(val, "sz:", 3) || !SDL_strncmp(val, "expand:", 7)) {
            bool ex = val[0] == 'e';
            const char *t = val + (ex ? 7 : 3);
            val_add(cur, name, ex ? LOM_REG_EXPAND_SZ : LOM_REG_SZ, t, (uint32_t)SDL_strlen(t) + 1);
        } else if (!SDL_strncmp(val, "bin:", 4)) {
            uint8_t buf[1024];
            uint32_t n = 0;
            for (const char *h = val + 4; hexv(h[0]) >= 0 && hexv(h[1]) >= 0 && n < sizeof buf; h += 2) buf[n++] = (uint8_t)(hexv(h[0]) * 16 + hexv(h[1]));
            val_add(cur, name, LOM_REG_BINARY, buf, n);
        }
    }
}

static void reg_load(void)
{
    if (SDL_GetAtomicInt(&R.state) == 2) return;
    if (SDL_CompareAndSwapAtomicInt(&R.state, 0, 1)) {
        char path[PATH_MAX_LOM];
        const char *env = SDL_getenv("LOM_REG_FILE");
        if (R.store[0]) SDL_strlcpy(path, R.store, sizeof path);
        else if (env && *env) SDL_strlcpy(path, env, sizeof path);
        else {
            const char *b = SDL_GetBasePath();
            SDL_snprintf(path, sizeof path, "%s%s", b ? b : "", "lom_registry.ini");
        }
        size_t sz = 0;
        char rp[PATH_MAX_LOM];
        char *buf = NULL;
        if (lom_files_prepare(path, rp, sizeof rp) == LOM_OK) buf = SDL_LoadFile(rp, &sz);
        if (buf) {
            char *t = SDL_malloc(sz + 1);
            if (t) {
                SDL_memcpy(t, buf, sz);
                t[sz] = 0;
                parse_store(t);
                SDL_free(t);
            }
            SDL_free(buf);
        }
        SDL_SetAtomicInt(&R.state, 2);
    } else {
        while (SDL_GetAtomicInt(&R.state) != 2) SDL_Delay(0);
    }
}

lom_regkey *lom_reg_open(uint32_t root, const lom_regkey *parent, const char *sub)
{
    reg_load();
    char path[512], s[512];
    canon(sub ? sub : "", s, sizeof s);
    if (parent) SDL_strlcpy(path, parent->path, sizeof path);
    else {
        const char *rn = root_name(root);
        if (!rn) return NULL;
        SDL_strlcpy(path, rn, sizeof path);
    }
    if (*s) {
        SDL_strlcat(path, "\\", sizeof path);
        SDL_strlcat(path, s, sizeof path);
    }
    size_t pl = SDL_strlen(path);
    bool found = false;
    for (int i = 0; i < R.n && !found; i++) {
        const char *kp = R.k[i].path;
        found = !SDL_strcasecmp(kp, path) || (!SDL_strncasecmp(kp, path, pl) && kp[pl] == '\\');
    }
    if (!found) return NULL;
    lom_regkey *k = SDL_calloc(1, sizeof *k);
    if (!k) return NULL;
    SDL_strlcpy(k->path, path, sizeof k->path);
    return k;
}

int lom_reg_query(const lom_regkey *k, const char *name, uint32_t *type, void *data, uint32_t *cb)
{
    if (!k) return LOM_E_ARG;
    reg_load();
    for (int i = 0; i < R.n; i++) {
        if (SDL_strcasecmp(R.k[i].path, k->path)) continue;
        for (int j = 0; j < R.k[i].n; j++) {
            struct reg_val *v = &R.k[i].v[j];
            if (SDL_strcasecmp(v->name, name ? name : "")) continue;
            if (type) *type = v->type;
            if (!data) {
                if (cb) *cb = v->len;
                return LOM_OK;
            }
            if (!cb) return LOM_E_ARG;
            if (*cb < v->len) {
                *cb = v->len;
                return LOM_E_MORE;
            }
            SDL_memcpy(data, v->data, v->len);
            *cb = v->len;
            return LOM_OK;
        }
    }
    return LOM_E_NOENT;
}

void lom_reg_close(lom_regkey *k)
{
    SDL_free(k);
}
