#include <stdlib.h>
#include <string.h>
#include "lom_platform.h"
#include "lom_native.h"

extern void lom_cb_cs_thunk(void *, int *) __asm__("__Z30ai_plan_attack_path_done_thunkPvPi");
extern void lom_cb_net_cb(void *, int **) __asm__("__Z13net_cb_437fa0P6G2BNetPPi");
static void **lom_cb_tab;
static int lom_cb_n, lom_cb_cap;
static volatile int lom_cb_lock;
static void grow_tab(void **tab, int *cap, size_t each)
{
    int more = *cap ? *cap * 2 : 256;
    void *p = realloc(*tab, (size_t)more * each);
    if (!p) abort();
    *tab = p;
    *cap = more;
}
int lom_cb_reg(void *p)
{
    int i, h;
    while (__sync_lock_test_and_set(&lom_cb_lock, 1)) {}
    for (i = 0; i < lom_cb_n; i++)
        if (lom_cb_tab[i] == p) break;
    if (i == lom_cb_n) {
        if (i == lom_cb_cap) grow_tab((void **)&lom_cb_tab, &lom_cb_cap, sizeof *lom_cb_tab);
        lom_cb_tab[i] = p;
        lom_cb_n = i + 1;
    }
    h = i + 1;
    __sync_lock_release(&lom_cb_lock);
    return h;
}
static unsigned long *lom_svb_tab;
static int lom_svb_n, lom_svb_cap;
unsigned long lom_sv_box(unsigned tag, unsigned long v)
{
    int i;
    unsigned t = tag & 0xff;
    if (t < 6 || t > 9) return v;
    while (__sync_lock_test_and_set(&lom_cb_lock, 1)) {}
    for (i = 0; i < lom_svb_n; i++)
        if (lom_svb_tab[i] == v) break;
    if (i == lom_svb_n) {
        if (i == lom_svb_cap) grow_tab((void **)&lom_svb_tab, &lom_svb_cap, sizeof *lom_svb_tab);
        lom_svb_tab[i] = v;
        lom_svb_n = i + 1;
    }
    __sync_lock_release(&lom_cb_lock);
    return (unsigned long)i + 1;
}
unsigned long lom_sv_unbox(unsigned tag, unsigned h)
{
    unsigned t = tag & 0xff;
    if (t < 6 || t > 9) return h;
    if (h < 1 || h > (unsigned)lom_svb_n) {
        lom_log(LOM_LOG_WARN, "bad script value handle tag %x h %u", tag, h);
        abort();
    }
    while (__sync_lock_test_and_set(&lom_cb_lock, 1)) {}
    unsigned long v = lom_svb_tab[h - 1];
    __sync_lock_release(&lom_cb_lock);
    return v;
}
void lom_job_cb(int kind, int h, int *q)
{
    void *o;
    if (h < 1 || h > lom_cb_n) {
        lom_log(LOM_LOG_WARN, "job callback bad handle kind %d h %d", kind, h);
        abort();
    }
    while (__sync_lock_test_and_set(&lom_cb_lock, 1)) {}
    o = lom_cb_tab[h - 1];
    __sync_lock_release(&lom_cb_lock);
    if (kind == 1) lom_cb_cs_thunk(o, q);
    else if (kind == 2) lom_cb_net_cb(o, (int **)q);
    else {
        lom_log(LOM_LOG_WARN, "job callback unknown kind %d h %d", kind, h);
        abort();
    }
}
void *lom_pl_field(void *t, int o)
{
    switch (o) {
    case 0x15a8: return (char *)t + 5872;
    case 0x15b0: return (char *)t + 5880;
    case 0x15b8: return (char *)t + 5888;
    case 0x15d8: return (char *)t + 5920;
    }
    abort();
}
char *lom_cs_arr(void *t) { char *r; memcpy(&r, (char *)t + 56, sizeof r); return r; }
int lom_cs_n(void *t) { int n; memcpy(&n, (char *)t + 64, sizeof n); return n; }
void lom_job_set(void *rec, int kind, int h) { char *c = (char *)rec; memcpy(c + 0xf0, &kind, 4); memcpy(c + 0xf4, &h, 4); }
void lom_job_run(const void *rec, int *q) { int k, h; memcpy(&k, (const char *)rec + 0xf0, 4); memcpy(&h, (const char *)rec + 0xf4, 4); lom_job_cb(k, h, q); }
const int lom_tn_off[5] = { 3440, 152, 328, 8008, 3392 };

#define LOM_G11_SUB_OFF 296
extern void lom_cs_delete_sym(void *) __asm__("__ZN4G8Cs19ai_plan_attack_dtorEv");
void lom_g11_sub_dtor(void *g)
{
    lom_cs_delete_sym((char *)g + LOM_G11_SUB_OFF);
}
