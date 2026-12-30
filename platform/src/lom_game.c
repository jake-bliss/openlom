#include "lom_platform.h"
#include <SDL3/SDL_assert.h>
#include <SDL3/SDL_atomic.h>
#include <stdio.h>
#include <string.h>

uint32_t lom_game_ticks(uint32_t site)
{
    uint32_t saved = lom_game_host_enter(site, 0);
    uint32_t v = lom_ticks_site(site);
    lom_game_host_leave(saved, 0);
    return v;
}

void lom_game_sleep(uint32_t ms)
{
    uint32_t saved = lom_game_host_enter(LOM_GAME_SLEEP, ms);
    lom_sleep_ms(ms);
    lom_game_host_leave(saved, 0);
}

void *lom_game_galloc(uint32_t flags, size_t bytes)
{
    uint32_t saved = lom_game_host_enter(LOM_GAME_GALLOC, flags);
    void *p = lom_alloc(bytes, (flags & LOM_GAME_GMEM_ZEROINIT) != 0);
    lom_game_host_leave(saved, p ? 0 : LOM_GAME_ERR_NOMEM);
    return p;
}

void *lom_game_gfree(void *h)
{
    uint32_t saved = lom_game_host_enter(LOM_GAME_GFREE, 0);
    lom_free(h);
    lom_game_host_leave(saved, 0);
    return NULL;
}

void *lom_game_glock(void *h)
{
    uint32_t saved = lom_game_host_enter(LOM_GAME_GLOCK, 0);
    lom_game_host_leave(saved, 0);
    return h;
}

int lom_game_gunlock(void *h)
{
    (void)h;
    uint32_t saved = lom_game_host_enter(LOM_GAME_GUNLOCK, 0);
    lom_game_host_leave(saved, 0);
    return 0;
}

void *lom_game_ghandle(const void *p)
{
    uint32_t saved = lom_game_host_enter(LOM_GAME_GHANDLE, 0);
    lom_game_host_leave(saved, 0);
    return (void *)p;
}

void *lom_game_lfree(void *h)
{
    uint32_t saved = lom_game_host_enter(LOM_GAME_LFREE, 0);
    lom_free(h);
    lom_game_host_leave(saved, 0);
    return NULL;
}

void lom_game_memstatus(void *ms)
{
    uint32_t saved = lom_game_host_enter(LOM_GAME_MEMSTATUS, 0);
    uint32_t v[8] = {32, 10, 0x7c000000u, 0x70000000u, 0x7c000000u, 0x70000000u, 0x7ffe0000u, 0x70000000u};
    memcpy(ms, v, sizeof v);
    lom_game_host_leave(saved, 0);
}

int32_t lom_game_xchg(volatile int32_t *target, int32_t value)
{
    uint32_t saved = lom_game_host_enter(LOM_GAME_XCHG, 0);
    int32_t old = SDL_SetAtomicInt((SDL_AtomicInt *)target, value);
    lom_game_host_leave(saved, 0);
    return old;
}

void *LOM_GAME_STDCALL lom_game_smem_alloc(size_t bytes, const char *file, int line, uint32_t flags)
{
    (void)file;
    (void)line;
    uint32_t saved = lom_game_host_enter(LOM_GAME_SMALLOC, flags);
    void *p = lom_alloc(bytes, (flags & LOM_GAME_SMEM_ZERO) != 0);
    lom_game_host_leave(saved, 0);
    return p;
}

int LOM_GAME_STDCALL lom_game_smem_free(void *p, const char *file, int line, uint32_t flags)
{
    (void)file;
    (void)line;
    (void)flags;
    uint32_t saved = lom_game_host_enter(LOM_GAME_SMFREE, 0);
    lom_free(p);
    lom_game_host_leave(saved, 0);
    return 1;
}

void *const lom_game_smem_alloc_p = (void *)lom_game_smem_alloc;
void *const lom_game_smem_free_p = (void *)lom_game_smem_free;

void *lom_game_valloc(void *addr, size_t bytes, uint32_t type, uint32_t prot)
{
    (void)type;
    (void)prot;
    uint32_t saved = lom_game_host_enter(LOM_GAME_VALLOC, 0);
    void *p = (addr || !bytes) ? NULL : lom_alloc(bytes, true);
    lom_game_host_leave(saved, p ? 0 : LOM_GAME_ERR_NOMEM);
    return p;
}

int lom_game_vfree(void *addr, size_t bytes, uint32_t type)
{
    uint32_t saved = lom_game_host_enter(LOM_GAME_VFREE, 0);
    int ok = addr != NULL && bytes == 0 && (type & LOM_GAME_MEM_RELEASE) != 0;
    if (ok) lom_free(addr);
    lom_game_host_leave(saved, 0);
    return ok;
}

uint32_t lom_game_lasterr(void)
{
    uint32_t saved = lom_game_host_enter(LOM_GAME_GETLASTERR, 0);
    lom_game_host_leave(saved, 0);
    return saved;
}

void lom_game_dbgstr(const char *s)
{
    uint32_t saved = lom_game_host_enter(LOM_GAME_DBGSTR, 0);
    lom_log(LOM_LOG_DEBUG, "%s", s ? s : "");
    lom_game_host_leave(saved, 0);
}

void lom_game_dbgbreak(void)
{
    lom_game_host_enter(LOM_GAME_DBGBREAK, 0);
    SDL_TriggerBreakpoint();
}

uint32_t lom_game_fmtmsg(uint32_t flags, const void *src, uint32_t id, uint32_t lang, char *buf, uint32_t size, void *args)
{
    uint32_t saved = lom_game_host_enter(LOM_GAME_FMTMSG, 0);
    if (!(flags & LOM_GAME_FMT_ALLOCATE)) return lom_game_host_fmtmsg(flags, src, id, lang, buf, size, args);
    char text[64];
    int n = snprintf(text, sizeof text, "Win32 error %lu\r\n", (unsigned long)id);
    char *p = lom_alloc((size_t)n + 1, false);
    if (!p) {
        lom_game_host_leave(saved, LOM_GAME_ERR_NOMEM);
        return 0;
    }
    memcpy(p, text, (size_t)n + 1);
    *(char **)buf = p;
    lom_game_host_leave(saved, 0);
    return (uint32_t)n;
}

int32_t lom_game_msgbox(const char *text, const char *cap, uint32_t type)
{
    uint32_t saved = lom_game_host_enter(LOM_GAME_MSGBOX, 0);
    int32_t r = LOM_GAME_IDOK;
    if (type & 0xf) r = lom_dialog_show(cap, text, type);
    else lom_message_box(cap, text);
    lom_game_host_leave(saved, 0);
    return r;
}

int32_t lom_game_ptinrect(const void *r, int32_t x, int32_t y)
{
    const int32_t *q = r;
    uint32_t saved = lom_game_host_enter(LOM_GAME_PTINRECT, 0);
    int32_t v = lom_point_in_ltrb(q[0], q[1], q[2], q[3], x, y);
    lom_game_host_leave(saved, 0);
    return v;
}

int32_t lom_game_guid(void *g)
{
    uint32_t saved = lom_game_host_enter(LOM_GAME_GUID, 0);
    uint8_t b[16];
    lom_guid(b);
    uint32_t d1 = ((uint32_t)b[0] << 24) | ((uint32_t)b[1] << 16) | ((uint32_t)b[2] << 8) | b[3];
    uint16_t d2 = (uint16_t)((b[4] << 8) | b[5]);
    uint16_t d3 = (uint16_t)((b[6] << 8) | b[7]);
    memcpy(g, &d1, 4);
    memcpy((char *)g + 4, &d2, 2);
    memcpy((char *)g + 6, &d3, 2);
    memcpy((char *)g + 8, b + 8, 8);
    lom_game_host_leave(saved, 0);
    return 0;
}

#define CS_MAGIC 0x314d4f4cu
#define CS_MAGIC_OFF 16
#define CS_BEING_MADE 0x3f4d4f4cu

static lom_mutex *cs_mutex(void *cs)
{
    uint32_t *magic = (uint32_t *)((char *)cs + CS_MAGIC_OFF);
    lom_mutex *m;
    for (;;) {
        uint32_t seen = __atomic_load_n(magic, __ATOMIC_ACQUIRE);
        if (seen == CS_MAGIC) break;
        if (seen != CS_BEING_MADE && __atomic_compare_exchange_n(magic, &seen, CS_BEING_MADE, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) {
            m = lom_mutex_create();
            memcpy(cs, &m, sizeof m);
            __atomic_store_n(magic, CS_MAGIC, __ATOMIC_RELEASE);
            return m;
        }
    }
    memcpy(&m, cs, sizeof m);
    return m;
}

void lom_game_cs_init(void *cs)
{
    uint32_t saved = lom_game_host_enter(LOM_GAME_CSINIT, 0);
    lom_mutex *m = lom_mutex_create();
    uint32_t magic = CS_MAGIC;
    memcpy(cs, &m, sizeof m);
    memcpy((char *)cs + CS_MAGIC_OFF, &magic, sizeof magic);
    lom_game_host_leave(saved, 0);
}

void lom_game_cs_enter(void *cs)
{
    uint32_t saved = lom_game_host_enter(LOM_GAME_CSENTER, 0);
    lom_mutex_lock(cs_mutex(cs));
    lom_game_host_leave(saved, 0);
}

void lom_game_cs_leave(void *cs)
{
    uint32_t saved = lom_game_host_enter(LOM_GAME_CSLEAVE, 0);
    lom_mutex_unlock(cs_mutex(cs));
    lom_game_host_leave(saved, 0);
}

void lom_game_cs_delete(void *cs)
{
    uint32_t saved = lom_game_host_enter(LOM_GAME_CSDELETE, 0);
    uint32_t magic;
    lom_mutex *m = NULL;
    memcpy(&magic, (char *)cs + CS_MAGIC_OFF, sizeof magic);
    if (magic == CS_MAGIC) {
        memcpy(&m, cs, sizeof m);
        lom_mutex_destroy(m);
    }
    m = NULL;
    magic = 0;
    memcpy(cs, &m, sizeof m);
    memcpy((char *)cs + CS_MAGIC_OFF, &magic, sizeof magic);
    lom_game_host_leave(saved, 0);
}

void *lom_game_event_create(void *sa, int32_t manual, int32_t initial, const char *name)
{
    lom_game_host_enter(LOM_GAME_CEVENT, 0);
    return lom_game_host_event_create(sa, manual, initial, name);
}

int32_t lom_game_event_set(void *h)
{
    lom_game_host_enter(LOM_GAME_SETEVENT, 0);
    return lom_game_host_event_set(h);
}

int32_t lom_game_event_reset(void *h)
{
    lom_game_host_enter(LOM_GAME_RESETEVENT, 0);
    return lom_game_host_event_reset(h);
}

uint32_t lom_game_wait(void *h, uint32_t ms)
{
    lom_game_host_enter(LOM_GAME_WAIT, 0);
    return lom_game_host_wait(h, ms);
}

int32_t lom_game_close(void *h)
{
    lom_game_host_enter(LOM_GAME_CLOSE, 0);
    return lom_game_host_close(h);
}

void *lom_game_createfile(const char *name, uint32_t access, uint32_t share, void *sa, uint32_t disp, uint32_t flags, void *tmpl)
{
    return lom_game_host_createfile(name, access, share, sa, disp, flags, tmpl);
}

void *lom_game_createmap(void *file, void *sa, uint32_t prot, uint32_t hi, uint32_t lo, const char *name)
{
    return lom_game_host_createmap(file, sa, prot, hi, lo, name);
}

void *lom_game_mapview(void *map, uint32_t access, uint32_t hi, uint32_t lo, uint32_t bytes)
{
    return lom_game_host_mapview(map, access, hi, lo, bytes);
}

int32_t lom_game_unmapview(const void *p)
{
    return lom_game_host_unmapview(p);
}

uint32_t lom_game_filesize(void *h, uint32_t *hi)
{
    return lom_game_host_filesize(h, hi);
}

int32_t lom_game_filetime(void *h, void *created, void *accessed, void *written)
{
    return lom_game_host_filetime(h, created, accessed, written);
}

int32_t lom_game_cmpfiletime(const void *a, const void *b)
{
    return lom_game_host_cmpfiletime(a, b);
}

int32_t lom_game_delfile(const char *name)
{
    return lom_game_host_delfile(name);
}

int32_t lom_game_mkdir(const char *name, void *sa)
{
    return lom_game_host_mkdir(name, sa);
}

uint32_t lom_game_tmppath(uint32_t n, char *buf)
{
    return lom_game_host_tmppath(n, buf);
}

uint32_t lom_game_tmpname(const char *dir, const char *prefix, uint32_t unique, char *out)
{
    return lom_game_host_tmpname(dir, prefix, unique, out);
}

uint32_t lom_game_modpath(void *module, char *buf, uint32_t size)
{
    return lom_game_host_modpath(module, buf, size);
}

uint32_t lom_game_drivetype(const char *root)
{
    return lom_game_host_drivetype(root);
}

int32_t lom_game_diskfree(const char *root, uint32_t *spc, uint32_t *bps, uint32_t *free_clusters, uint32_t *total_clusters)
{
    return lom_game_host_diskfree(root, spc, bps, free_clusters, total_clusters);
}

int32_t lom_game_regopen(uint32_t parent, const char *sub, uint32_t opt, uint32_t sam, uint32_t *out)
{
    return lom_game_host_regopen(parent, sub, opt, sam, out);
}

int32_t lom_game_regquery(uint32_t key, const char *name, uint32_t *res, uint32_t *type, uint8_t *data, uint32_t *cb)
{
    return lom_game_host_regquery(key, name, res, type, data, cb);
}

int32_t lom_game_regclose(uint32_t key)
{
    return lom_game_host_regclose(key);
}

int *lom_path_pts(const void *path)
{
    return (int *)((char *)path + 4);
}

int *lom_player_grid(const void *player)
{
    return (int *)((char *)player + 164);
}
