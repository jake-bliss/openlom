#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
typedef unsigned char *G10Src;
#else
typedef lom_iptr G10Src;
#endif
#ifdef __LP64__
struct G10Qh {
    void **cur;
    void **end;
};
struct __attribute__((aligned(8))) G10Qe {
    char p[8];
    int k4;
#else
struct G10Qh {
    unsigned *cur;
    unsigned *end;
};
struct G10Qe {
    char p[4];
    int k4;
#endif
    int f4f57d0(G10Src a, int b, int c) __asm__("__ZN5G10Ld15obj_load_4f57d0EliPv");
    void f4f5840() __asm__("__ZN6G10Bf226imp_record_reserve_scratchEv");
};
#ifdef __LP64__
struct G10Qm {
    char p[0x118];
    char *base;
    G10Qh *q;
    void f4f5660(void **out) __asm__("__ZN6G10Stk14stk_pop_4f5660EPPv");
    int imp_pool_load(G10Src a, int b, void **out, int c) __asm__("__ZN5G10Qm13imp_pool_loadEliPPvi");
};
int G10Qm::imp_pool_load(G10Src a, int b, void **out, int c)
{
    void **cur = q->cur;
    void *e;
    if (cur >= q->end)
        e = 0;
    else {
        e = *cur;
        q->cur = cur + 1;
    }
    int r;
    if (e == 0)
        r = 3;
    else {
        *out = e;
        int n = (int)(((char *)e - base) / (56 + 0 * (int)sizeof(char)));
        G10Qe *g = (G10Qe *)e;
        r = g->f4f57d0(a, b, c);
        if (r == 0)
            g->k4 = n;
        if (r != 0) {
            f4f5660(out);
            if (r != 0)
                return r;
        }
        g->f4f5840();
    }
    return r;
}
#else
struct G10Qm {
    char p[0x114];
    int base;
    G10Qh *q;
    void f4f5660(int *out);
    int imp_pool_load(lom_iptr a, int b, int *out, int c);
};
int G10Qm::imp_pool_load(lom_iptr a, int b, int *out, int c)
{
    unsigned *cur = q->cur;
    int e;
    if (cur >= q->end)
        e = -1;
    else {
        e = *cur;
        q->cur = cur + 1;
    }
    int r;
    if (e < 0)
        r = 3;
    else {
        *out = e;
        int n = (e - base) >> 5;
        G10Qe *g = (G10Qe *)e;
        r = g->f4f57d0(a, b, c);
        if (r == 0)
            g->k4 = n;
        if (r != 0) {
            f4f5660(out);
            if (r != 0)
                return r;
        }
        g->f4f5840();
    }
    return r;
}
#endif
