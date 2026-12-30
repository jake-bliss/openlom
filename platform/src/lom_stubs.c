#include "lom_platform.h"
#include <string.h>


int lom_net_available(void) { return 0; }
void lom_debug_text(int x, int y, const char *s) { (void)x; (void)y; (void)s; }
uint32_t lom_stub_last_error;
void (*lom_game_host_flush)(int force);
uint32_t lom_game_host_enter(uint32_t op, uint32_t arg)
{
    if (lom_game_host_flush) {
        if (op == LOM_GAME_SLEEP) {
            if (arg) lom_game_host_flush(1);
        } else if (op < LOM_GAME_SLEEP) {
            lom_game_host_flush(0);
        }
    }
    return op == LOM_GAME_GETLASTERR ? lom_stub_last_error : 0;
}
void lom_game_host_leave(uint32_t saved, uint32_t err) { (void)saved; (void)err; }
uint32_t lom_game_host_fmtmsg(uint32_t flags, const void *src, uint32_t id, uint32_t lang, char *buf, uint32_t size, void *args)
{
    (void)flags; (void)src; (void)id; (void)lang; (void)buf; (void)size; (void)args;
    return 0;
}
void *lom_game_host_event_create(void *sa, int32_t manual, int32_t initial, const char *name)
{
    (void)sa;
    (void)name;
    return lom_event_create(manual != 0, initial != 0);
}

int32_t lom_game_host_event_set(void *h) { lom_event_set(h); return 1; }

int32_t lom_game_host_event_reset(void *h) { lom_event_reset(h); return 1; }

uint32_t lom_game_host_wait(void *h, uint32_t ms) { return lom_event_wait(h, (int32_t)ms) ? 0 : 0x102; }

int32_t lom_game_host_close(void *h) { lom_event_destroy(h); return 1; }

void *lom_game_host_createfile(const char *name, uint32_t access, uint32_t share, void *sa, uint32_t disp, uint32_t flags, void *tmpl) { (void)name; (void)access; (void)share; (void)sa; (void)disp; (void)flags; (void)tmpl; return (void *)-1; }
void *lom_game_host_createmap(void *file, void *sa, uint32_t prot, uint32_t hi, uint32_t lo, const char *name) { (void)file; (void)sa; (void)prot; (void)hi; (void)lo; (void)name; return NULL; }
void *lom_game_host_mapview(void *map, uint32_t access, uint32_t hi, uint32_t lo, uint32_t bytes) { (void)map; (void)access; (void)hi; (void)lo; (void)bytes; return NULL; }
int32_t lom_game_host_unmapview(const void *p) { (void)p; return 0; }
uint32_t lom_game_host_filesize(void *h, uint32_t *hi) { (void)h; (void)hi; return 0; }
int32_t lom_game_host_filetime(void *h, void *created, void *accessed, void *written) { (void)h; (void)created; (void)accessed; (void)written; return 0; }
int32_t lom_game_host_cmpfiletime(const void *a, const void *b) { (void)a; (void)b; return 0; }
int32_t lom_game_host_delfile(const char *name) { (void)name; return 0; }
static int lom_inside_game_folder(const char *p)
{
    if (!p || !*p || *p == '/' || *p == '\\' || strchr(p, ':')) return 0;
    while (*p) {
        size_t n = strcspn(p, "/\\");
        if (n == 2 && p[0] == '.' && p[1] == '.') return 0;
        p += n;
        while (*p == '/' || *p == '\\') p++;
    }
    return 1;
}
int32_t lom_game_host_mkdir(const char *name, void *sa)
{
    (void)sa;
    int r = lom_inside_game_folder(name) ? lom_dir_create(name) : LOM_E_ACCESS;
    if (r == LOM_OK) return 1;
    lom_stub_last_error = r == LOM_E_EXIST ? 183 : r == LOM_E_NOPATH ? 3 : 5;
    return 0;
}
uint32_t lom_game_host_tmppath(uint32_t n, char *buf) { (void)n; (void)buf; return 0; }
uint32_t lom_game_host_tmpname(const char *dir, const char *prefix, uint32_t unique, char *out) { (void)dir; (void)prefix; (void)unique; (void)out; return 0; }
uint32_t lom_game_host_modpath(void *module, char *buf, uint32_t size)
{
    (void)module;
    if (!buf || !size) return 0;
    buf[0] = 0;
    if (lom_module_path(buf, size) != LOM_OK) {
        buf[0] = 0;
        return 0;
    }
    return (uint32_t)strlen(buf);
}
uint32_t lom_game_host_drivetype(const char *root) { (void)root; return 1; }
int32_t lom_game_host_diskfree(const char *root, uint32_t *spc, uint32_t *bps, uint32_t *free_clusters, uint32_t *total_clusters) { (void)root; (void)spc; (void)bps; (void)free_clusters; (void)total_clusters; return 0; }
int32_t lom_game_host_regopen(uint32_t parent, const char *sub, uint32_t opt, uint32_t sam, uint32_t *out) { (void)parent; (void)sub; (void)opt; (void)sam; (void)out; return 2; }
int32_t lom_game_host_regquery(uint32_t key, const char *name, uint32_t *res, uint32_t *type, uint8_t *data, uint32_t *cb) { (void)key; (void)name; (void)res; (void)type; (void)data; (void)cb; return 2; }
int32_t lom_game_host_regclose(uint32_t key) { (void)key; return 6; }
