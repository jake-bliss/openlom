#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/file_windows.h"
#include "../../include/lom/lp64.h"
extern char g_579274[];
#pragma intrinsic(strcpy)
extern "C" char *strcpy(char *, const char *);
void *__stdcall f533864(int, const char *, int, int) throw();
#ifdef __LP64__
#define E3ITEM_BYTES 0x38
void *lom_584aac;
void *lom_584ad4;
#else
#define E3ITEM_BYTES 0x20
#endif
struct E3Item {
    char p[E3ITEM_BYTES];
    E3Item() __asm__("__ZN4D1CeC1Ev");
    ~E3Item() __asm__("__ZN1DD1Ev");
    static void *operator new[](__SIZE_TYPE__ n) { return eng_dbg_alloc(LOM_SZ32(n), str_storm_h_path_newerstorm, 0x3fa, 0); }
    static void operator delete[](void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
};
#ifdef __LP64__
struct E3Stk {
    E3Item **cur;
    E3Item **end;
    E3Item **base;
};
#else
struct E3Stk {
    unsigned cur;
    unsigned end;
    unsigned base;
};
#endif
struct E3Snd {
    char p00[0x10];
    char name[0x104];
    E3Item *items;
    E3Stk *stk;
    void snd_init_pool_4f5440();
};
void E3Snd::snd_init_pool_4f5440()
{
#ifdef __LP64__
    lom_584aac = this;
    lom_584ad4 = this;
    items = new E3Item[500];
    E3Stk *ns = (E3Stk *)f533864(sizeof(E3Stk), str_storm_h_path_newerstorm, 0x3ef, 0);
    if (ns) {
        ns->base = (E3Item **)f533864(500 * sizeof(E3Item *), str_storm_h_path_newerstorm, 0x3fa, 0);
        ns->end = ns->base + 500;
        ns->cur = ns->end;
        E3Item *ip = items;
        for (E3Item **e = ns->end; e > ns->base; ip++) {
            e--;
            ns->cur = e;
            *e = ip;
        }
    }
    stk = ns;
    strcpy(name, g_579274);
    return;
#else
    g_584aac = (int)this;
    g_584ad4 = (int)this;
    items = new E3Item[500];
    E3Stk *s = (E3Stk *)f533864(0xc, str_storm_h_path_newerstorm, 0x3ef, 0);
    if (s) {
        unsigned *p = (unsigned *)items;
        s->base = (unsigned)f533864(2000, str_storm_h_path_newerstorm, 0x3fa, 0);
        s->end = s->base + 2000;
        s->cur = s->end;
        if (s->end > s->base) {
            unsigned e = s->end;
            do {
                s->cur = e - 4;
                *(unsigned *)(e - 4) = (unsigned)p;
                e = s->cur;
                p += 8;
            } while (e > s->base);
        }
    } else {
        s = 0;
    }
    stk = s;
    strcpy(name, g_579274);
#endif
}
