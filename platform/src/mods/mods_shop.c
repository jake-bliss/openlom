#include "mods_shop.h"
#include "mods_known.h"
#include "lom_version.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char LIST_URL[] = "https://lordsofmagic.net/mods/list.txt";
/* What "tools/modlist.py public" prints for the list's private key. */
static const char LIST_KEY[] = "411d31bd019bc014b9c3d33463dccba06160b8c2a0ec212c9f05a62fd317cd9f";
#ifndef LOM_MODS_TEST_LIST
_Static_assert(sizeof LIST_KEY == 65, "set LIST_KEY in mods_shop.c to the mod list's public key");
#endif

enum { PATH_N = 1024, MARGIN = 64 << 20 };
enum { IDLE, LISTING, GETTING, BUILDING };

static lom_shop g_shop;
static char g_mods[PATH_N], g_part[PATH_N];
static lom_get *g_get;
static int g_phase, g_pick;

static int source(const char **url, uint8_t key[32])
{
    const char *u = LIST_URL, *k = LIST_KEY;
#ifdef LOM_MODS_TEST_LIST
    const char *env_url = getenv("LOM_MODS_TEST_URL"), *env_key = getenv("LOM_MODS_TEST_KEY");
    if (env_url && env_key) u = env_url, k = env_key;
#endif
    if (!lom_list_url_ok(u) || strlen(k) != 64) return 0;
    for (int i = 0; i < 32; i++) {
        unsigned v;
        if (sscanf(k + 2 * i, "%2x", &v) != 1) return 0;
        key[i] = (uint8_t)v;
    }
    *url = u;
    return 1;
}

int lom_shop_offered(void)
{
    const char *url;
    uint8_t key[32];
    return source(&url, key);
}

const lom_shop *lom_shop_state(void) { return &g_shop; }

static void shop_tell(const char *one, const char *two)
{
    snprintf(g_shop.told1, sizeof g_shop.told1, "%s", one);
    snprintf(g_shop.told2, sizeof g_shop.told2, "%s", two);
}

static void stop(const char *one, const char *two)
{
    lom_get_end(g_get);
    free(g_get);
    g_get = NULL;
    g_phase = IDLE;
    g_shop.busy = 0;
    shop_tell(one, two);
    if (one[0]) SDL_Log("mods: %s %s", one, two);
}

static void look(void)
{
    for (int i = 0; i < g_shop.list.count; i++) {
        const lom_list_entry *e = &g_shop.list.mods[i];
        char have[32];
        lom_list_installed(g_mods, e->id, have, sizeof have);
        const char *one, *two;
        if (lom_known_blocks(e->id, &one, &two)) {
            g_shop.state[i] = LOM_SHOP_IN_FILES;
            continue;
        }
        g_shop.state[i] = !have[0] ? LOM_SHOP_INSTALL : lom_list_newer(e->version, have) ? LOM_SHOP_UPDATE : LOM_SHOP_HAVE;
    }
}

void lom_shop_open(const char *mods)
{
    static const char offline[] = "Could not reach the mod list.";
    const char *url;
    uint8_t key[32];
    char why[96], folder[PATH_N];
    stop("", "");
    memset(&g_shop, 0, sizeof g_shop);
    snprintf(g_mods, sizeof g_mods, "%s", mods);
    if (!source(&url, key) || !SDL_CreateDirectory(mods) || snprintf(folder, sizeof folder, "%s/.download", mods) >= (int)sizeof folder ||
        !SDL_CreateDirectory(folder) || snprintf(g_part, sizeof g_part, "%s/list", folder) >= (int)sizeof g_part) {
        stop("The mod list cannot be used here", "");
        return;
    }
    SDL_RemovePath(g_part);
    g_get = lom_get_start(url, g_part, LOM_LIST_BYTES, why, sizeof why);
    if (!g_get) {
        stop(offline, why);
        return;
    }
    g_phase = LISTING;
    g_shop.busy = 1;
    shop_tell("Reaching the mod list...", "Press Esc to stop");
}

static void listed(void)
{
    const char *url;
    uint8_t key[32];
    char why[96] = "The mod list cannot be read";
    size_t len = 0;
    char *text = SDL_LoadFile(g_part, &len);
    SDL_RemovePath(g_part);
    int ok = text && source(&url, key) && lom_list_read(text, len, key, &g_shop.list, why, sizeof why) &&
             lom_list_fresh(g_mods, &g_shop.list, why, sizeof why);
    SDL_free(text);
    if (!ok) memset(&g_shop.list, 0, sizeof g_shop.list);
    look();
    stop(ok ? "" : why, "");
}

void lom_shop_install(int i)
{
    if (g_phase != IDLE || i < 0 || i >= g_shop.list.count) return;
    const lom_list_entry *e = &g_shop.list.mods[i];
    char mine[64], why[96];
    SDL_PathInfo info;
    const char *one, *two;
    if (lom_known_blocks(e->id, &one, &two)) {
        stop(one, two);
        return;
    }
    if (g_shop.state[i] == LOM_SHOP_HAVE) return;
    snprintf(mine, sizeof mine, "%d.%d.%d.%d", LOM_VERSION_MAJOR, LOM_VERSION_MINOR, LOM_VERSION_PATCH, LOM_VERSION_TEST);
    if (e->min_openlom[0] && lom_list_newer(e->min_openlom, mine)) {
        stop("This mod needs a newer openlom", "");
        return;
    }
    if (!lom_list_part(g_mods, e, g_part, sizeof g_part)) {
        stop("Cannot write in the mods folder", "");
        return;
    }
    uint64_t had = SDL_GetPathInfo(g_part, &info) ? info.size : 0;
    if (had > e->size) SDL_RemovePath(g_part), had = 0;
    if (lom_list_free_space(g_mods) < e->size - had + e->installed_size + MARGIN) {
        stop("Not enough free disk space", "");
        return;
    }
    g_pick = i;
    g_shop.busy = 1;
    if (had == e->size) {
        g_phase = BUILDING;
        shop_tell("Building the mod...", "");
        return;
    }
    g_get = lom_get_start(e->url, g_part, e->size, why, sizeof why);
    if (!g_get) {
        stop(why, "");
        return;
    }
    g_phase = GETTING;
    shop_tell("Downloading...", "Press Esc to cancel");
}

static void build(void)
{
    const lom_list_entry *e = &g_shop.list.mods[g_pick];
    char why[96];
    int did = lom_list_install(g_mods, e, g_part, lom_mods_in_use(e->id), why, sizeof why);
    look();
    if (did == LOM_LIST_ADDED) stop("Installed. It is switched off:", "turn it on in Mods, then Apply");
    else if (did == LOM_LIST_UPDATED) stop("Updated", "Its saved games are kept");
    else if (did == LOM_LIST_AT_RESTART) stop("The update takes its place", "the next time you start the game");
    else stop(why, "");
}

void lom_shop_step(int cancel)
{
    if (g_phase == BUILDING) {
        build();
        return;
    }
    if (g_phase == IDLE) return;
    if (cancel) {
        stop(g_phase == GETTING ? "Cancelled. Press Install to go on" : "Stopped", "");
        return;
    }
    uint64_t have = 0;
    char why[96] = "";
    SDL_Delay(100);
    int done = lom_get_poll(g_get, &have, why, sizeof why);
    if (done < 0) {
        stop(why, g_phase == LISTING ? "Mods you have still work" : "");
    } else if (done && g_phase == LISTING) {
        listed();
    } else if (done) {
        lom_get_end(g_get);
        free(g_get);
        g_get = NULL;
        g_phase = BUILDING;
        shop_tell("Building the mod...", "");
    } else if (g_phase == GETTING) {
        char one[96];
        snprintf(one, sizeof one, "Downloading %.1f of %.1f MB", (double)have / 1e6, (double)g_shop.list.mods[g_pick].size / 1e6);
        shop_tell(one, "Press Esc to cancel");
    }
}
