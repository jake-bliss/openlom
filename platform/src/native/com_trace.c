#include <dlfcn.h>
#include <execinfo.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "lom_platform.h"
#include "lom_native.h"

void lom_bypass_log(const char *s)
{
    fprintf(stderr, "lom bypass: %s\n", s);
}

static volatile int wd_last_throw, wd_throws;
static volatile unsigned wd_tag;
static volatile int wd_lo, wd_idx, wd_dep;
static const char *volatile wd_name;

void lom_dictfull(int count, int top, int key, int cap)
{
    static int n;
    if (n < 20) { n++; lom_log(LOM_LOG_WARN, "dictfull count=%d top=%d key=%d cap=%d lastname=%s lastidx=%d", count, top, key, cap, wd_name ? wd_name : "-", wd_idx); }
}

long lom_unsolved(const char *site, int cls, long off)
{
    static const char *tab[16384];
    static int trap = -1;
    if (trap < 0) {
        const char *e = getenv("LOM_UNSOLVED_TRAP");
        trap = e && *e == '1';
    }
    unsigned h = (unsigned)(((unsigned long)site >> 3) * 2654435761u) & 16383;
    while (tab[h] && tab[h] != site)
        h = (h + 1) & 16383;
    if (!tab[h]) {
        tab[h] = site;
        lom_log(LOM_LOG_WARN, "unsolved %d %s off=%ld", cls, site, off);
    }
    if (trap)
        abort();
    return off;
}

void lom_dbg_tn(const char *tag, long a, long b, long c, long d)
{
    static const char *names[32];
    static unsigned cnt[32];
    static int on = -1;
    if (on < 0) on = getenv("LOM_TNPROBE") != NULL;
    if (!on) return;
    int k = 0;
    while (k < 31 && names[k] && strcmp(names[k], tag)) k++;
    if (!names[k]) names[k] = tag;
    unsigned n = ++cnt[k];
    if (n <= 24 || !(n & (n - 1)) || (tag[0] == 'Z' && n <= 6000)) lom_log(LOM_LOG_WARN, "tnprobe %s %ld %ld %ld %ld n%u", tag, a, b, c, d, n);
}

void lom_bad_tag(unsigned tag, long payload, int idx, int depth)
{
    static int n;
    if (n < 2) {
        void *fr[14];
        int k = backtrace(fr, 14);
        fflush(stdout);
        backtrace_symbols_fd(fr, k, 2);
    }
    if (n < 4000) { n++; lom_log(LOM_LOG_WARN, "badtag tag=%x payload=%lx idx=%d depth=%d lastname=%s lastidx=%d", tag, payload, idx, depth, wd_name ? wd_name : "-", wd_idx); }
}

void lom_script_trace(int code)
{
    static int n;
    static int off = -1;
    if (off < 0) { const char *e = getenv("LOM_SCRIPT_TRACE"); off = e && *e == '0'; }
    wd_last_throw = code;
    wd_throws++;
    if (off) return;
    if (n < 60) { n++; lom_log(LOM_LOG_WARN, "script-throw code=%d", code); }
    if (wd_throws <= 3) { void *fr[16]; int k = backtrace(fr, 16); fflush(stdout); backtrace_symbols_fd(fr, k, 2); }
}

void lom_for_trace(const void *a, const void *b, const void *c, const void *p)
{
    static int n;
    if (n < 120) {
        n++;
        lom_log(LOM_LOG_WARN, "script-for init=%x:%d inc=%x:%d lim=%x:%d body=%x", *(const unsigned *)a, *(const int *)((const char *)a + 8),
                *(const unsigned *)b, *(const int *)((const char *)b + 8), *(const unsigned *)c, *(const int *)((const char *)c + 8), *(const unsigned *)p);
    }
}

typedef struct { int a, b, c, cur; long iters; } wd_for_t;
static wd_for_t wd_fors[8];
static volatile int wd_fdepth, wd_depth, wd_started;
static volatile long wd_top_start, wd_beat, wd_limit = 10000;
static void *volatile wd_gs;


typedef struct { const char *nm; char kind; int depth; int na; unsigned t[3]; long v[3]; int rn; unsigned rt; long rv; int err; } vmt_ent;
static vmt_ent vmt_ring[200];
static unsigned long vmt_rn;
static int vmt_skip, vmt_nlog;
static int vmt_mask = -2, vmt_player = -1, vmt_dumped, vmt_started;
static long vmt_turn_ms, vmt_ops, vmt_starts;
static const void *vmt_army_ptr;
static int vmt_army_id, vmt_army_done[16];
static long vmt_now(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000L + ts.tv_nsec / 1000000L;
}
static int vmt_on_(void)
{
    if (vmt_mask == -2) { const char *e = getenv("LOM_VMTRACE"); vmt_mask = e ? atoi(e) : 0; }
    if (!vmt_mask || vmt_player < 0 || vmt_player > 15) return 0;
    return (vmt_mask >> vmt_player) & 1;
}
int lom_vmt_on(void) { return vmt_on_(); }
static void vmt_armydump(const char *why)
{
    if (!vmt_army_ptr) return;
    const int *w = (const int *)vmt_army_ptr;
    char line[400];
    int n = 0;
    lom_log(LOM_LOG_WARN, "vmt army %s p%d id=%d ptr=%p", why, vmt_player, vmt_army_id, vmt_army_ptr);
    line[0] = 0;
    for (int i = 0; i < 0x200; i++) {
        if (!w[i]) continue;
        n += snprintf(line + n, sizeof line - n, " %x=%x", i * 4, (unsigned)w[i]);
        if (n > 300) { lom_log(LOM_LOG_WARN, "vmt aw%s", line); n = 0; line[0] = 0; }
    }
    if (n) lom_log(LOM_LOG_WARN, "vmt aw%s", line);
}
static void vmt_dump(const char *why)
{
    unsigned long n = vmt_rn;
    unsigned long from = n > 200 ? n - 200 : 0;
    lom_log(LOM_LOG_WARN, "vmt DUMP %s p%d ops=%ld starts=%ld ring=%lu", why, vmt_player, vmt_ops, vmt_starts, n);
    for (unsigned long i = from; i < n; i++) {
        vmt_ent *e = &vmt_ring[i % 200];
        lom_log(LOM_LOG_WARN, "vmt r%lu %c d%d %s a=%d[%x:%ld %x:%ld %x:%ld] -> n%d %x:%ld err%d", i, e->kind, e->depth, e->nm, e->na, e->t[0], e->v[0], e->t[1], e->v[1], e->t[2], e->v[2], e->rn, e->rt, e->rv, e->err);
    }
    vmt_armydump("at-dump");
}
static void *vmt_thread(void *arg)
{
    (void)arg;
    for (;;) {
        usleep(500000);
        if (vmt_on_() && !vmt_dumped && vmt_now() - vmt_turn_ms > 20000) {
            vmt_dumped = 1;
            vmt_dump("no-progress-20s");
        }
    }
    return 0;
}
void lom_vmt_player(int p)
{
    if (vmt_mask == -2) vmt_on_();
    if (!vmt_mask || p == vmt_player) return;
    vmt_player = p;
    vmt_turn_ms = vmt_now();
    vmt_dumped = 0;
    vmt_ops = 0;
    vmt_starts = 0;
    vmt_nlog = 0;
    vmt_army_ptr = 0;
    if (!vmt_started) { vmt_started = 1; pthread_t t; pthread_create(&t, 0, vmt_thread, 0); pthread_detach(t); }
    lom_log(LOM_LOG_WARN, "vmt turn-start p%d active=%d", p, vmt_on_());
}
void lom_vmt_pre(void *op, const void *top, int avail, int depth)
{
    if (!vmt_on_() || vmt_skip) return;
    Dl_info di;
    vmt_ent *e = &vmt_ring[vmt_rn++ % 200];
    memset(e, 0, sizeof *e);
    e->nm = (dladdr(op, &di) && di.dli_sname) ? di.dli_sname : "?";
    e->kind = 'O';
    e->depth = depth;
    e->na = avail;
    for (int i = 0; i < 3 && i < avail; i++) { e->t[i] = *(const unsigned *)((const char *)top + 16 * i); e->v[i] = *(const long *)((const char *)top + 16 * i + 8); }
    vmt_ops++;
}
void lom_vmt_post(const void *top, int avail)
{
    if (!vmt_on_() || vmt_skip) return;
    vmt_ent *e = &vmt_ring[(vmt_rn - 1) % 200];
    e->rn = avail;
    if (avail > 0) { e->rt = *(const unsigned *)top; e->rv = *(const long *)((const char *)top + 8); }
}
void lom_vmt_name(const char *name, int depth, int idx)
{
    if (!vmt_on_() || vmt_skip) return;
    vmt_ent *e = &vmt_ring[vmt_rn++ % 200];
    memset(e, 0, sizeof *e);
    e->nm = name ? name : "-";
    e->kind = 'N';
    e->depth = depth;
    e->na = idx;
}

const char *lom_script_error_text;
void lom_vmt_err(int code, const char *text)
{
    lom_script_error_text = text;
    if (!vmt_on_()) return;
    vmt_ent *e = &vmt_ring[vmt_rn++ % 200];
    memset(e, 0, sizeof *e);
    e->nm = "THROW";
    e->kind = 'E';
    e->err = code;
    lom_log(LOM_LOG_WARN, "vmt THROW p%d code=%d text=%s ops=%ld", vmt_player, code, text ? text : "-", vmt_ops);
}
void lom_vmt_army(const void *rec, int id, int step, int steps)
{
    if (!vmt_on_()) return;
    if (vmt_player < 0 || vmt_player > 15) return;
    vmt_army_ptr = rec;
    vmt_army_id = id;
    if (!vmt_army_done[vmt_player]) {
        vmt_army_done[vmt_player] = 1;
        vmt_armydump("first-step");
    }
    (void)step; (void)steps;
}
static void vmt_top(int enter)
{
    if (!vmt_on_()) return;
    if (enter) {
        void *fr[10];
        int k = backtrace(fr, 10);
        char buf[600];
        int n = 0;
        buf[0] = 0;
        vmt_skip = 0;
        for (int i = 2; i < k && i < 9; i++) {
            Dl_info di;
            const char *nm = (dladdr(fr[i], &di) && di.dli_sname) ? di.dli_sname : "?";
            if (strstr(nm, "bar_draw") || strstr(nm, "draw")) vmt_skip = 1;
            n += snprintf(buf + n, sizeof buf - n, " < %s", nm);
        }
        if (vmt_skip) return;
        vmt_starts++;
        if (vmt_nlog++ < 400) lom_log(LOM_LOG_WARN, "vmt START p%d #%ld%s", vmt_player, vmt_starts, buf);
    } else if (!vmt_skip) {
        if (vmt_nlog < 400) lom_log(LOM_LOG_WARN, "vmt END p%d ops=%ld", vmt_player, vmt_ops);
    }
}
void lom_wd_item(unsigned tag, int lo, int idx, int depth, const char *name)
{
    if (vmt_mask != 0 && vmt_on_()) lom_vmt_name(name, depth, idx);
    wd_tag = tag; wd_lo = lo; wd_idx = idx; wd_dep = depth; wd_name = name;
}

static long wd_now(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000L + ts.tv_nsec / 1000000L;
}

void lom_wd_beat(void) { wd_beat = wd_now(); }

static void *wd_thread(void *arg)
{
    long last = 0;
    (void)arg;
    for (;;) {
        usleep(250000);
        long now = wd_now();
        int top = wd_depth > 0 && now - wd_top_start > wd_limit;
        int pump = wd_beat != 0 && now - wd_beat > wd_limit;
        if (!(top || pump) || now - last < 2000) continue;
        last = now;
        char buf[600];
        buf[0] = 0;
        if (wd_depth > 0) snprintf(buf, sizeof buf, "op=%x:%d name=%s item=%d procdepth=%d", wd_tag, wd_lo, wd_name ? wd_name : "-", wd_idx, wd_dep);
        int fd = wd_fdepth;
        if (fd > 8) fd = 8;
        char fb[200];
        fb[0] = 0;
        if (fd > 0) {
            wd_for_t *f = &wd_fors[fd - 1];
            snprintf(fb, sizeof fb, "for depth=%d init=%d inc=%d lim=%d cur=%d iters=%ld", fd, f->a, f->b, f->c, f->cur, f->iters);
        }
        lom_log(LOM_LOG_WARN, "WATCHDOG top=%d(%ldms) pump=%d(%ldms) throws=%d last=%d | %s | %s", top, wd_depth > 0 ? now - wd_top_start : 0L, pump, wd_beat ? now - wd_beat : 0L, wd_throws, wd_last_throw, fb, buf);
    }
    return 0;
}

void lom_wd_top(void *gs, int enter)
{
    if (!wd_started) {
        wd_started = 1;
        wd_beat = wd_now();
        if (getenv("LOM_WD_MS") && atol(getenv("LOM_WD_MS")) > 0) wd_limit = atol(getenv("LOM_WD_MS"));
        if (!getenv("LOM_WATCHDOG_OFF")) {
            pthread_t t;
            pthread_create(&t, 0, wd_thread, 0);
            pthread_detach(t);
        }
    }
    if (enter) {
        if (wd_depth++ == 0) { wd_top_start = wd_now(); wd_gs = gs; vmt_top(1); }
    } else if (wd_depth > 0) {
        wd_depth--;
        if (wd_depth == 0) vmt_top(0);
    }
}

static int wd_iv(const void *p) { return *(const int *)((const char *)p + 8); }

void lom_wd_for(int op, const void *pa, const void *pb, const void *pc)
{
    int a = 0, b = 0, c = 0;
    if (op == 0) { a = wd_iv(pa); b = wd_iv(pb); c = wd_iv(pc); } else if (op == 2) a = wd_iv(pa);
    if (op == 0) {
        int d = wd_fdepth;
        if (d < 8) { wd_fors[d].a = a; wd_fors[d].b = b; wd_fors[d].c = c; wd_fors[d].cur = a; wd_fors[d].iters = 0; }
        wd_fdepth = d + 1;
    } else if (op == 1) {
        if (wd_fdepth > 0) wd_fdepth--;
    } else {
        int d = wd_fdepth - 1;
        if (d >= 0 && d < 8) { wd_fors[d].cur = a; wd_fors[d].iters++; }
    }
}
