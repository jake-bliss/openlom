#include "../../include/lom/unit.h"
#ifdef __LP64__
#include "../../include/lom/game/core/pools.h"
struct Nd {
    int wt() __asm__("__ZN1T19army_helper_sortkeyEv");
};
struct Self {
    
    char *tt() __asm__("__ZN5G12Sl21unit_get_figure_groupEv");
    void army_helper_5284c0(int *a, int *b, int *c, int *d);
};
struct Tt {
    char pad[0x2c];
};
void Self::army_helper_5284c0(int *a, int *b, int *c, int *d)
{
    char *self = (char *)this;
    int best = -1;
    int bw = 0;
    *a = -1;
    *b = 0;
    G12Eff *p = (G12Eff *)((G12St *)this)->f18;
    unsigned fl = 0;
    int sa = -1;
    int sb = 0;
    for (; p != 0; p = p->next) {
        int k = p->f14;
        if (-1 < k) {
            int w = ((Nd *)p)->wt();
            unsigned u = p->f10;
            if ((u & 0x2000000) != 0) {
                sa = p->f14;
                sb = p->f18;
            } else {
                if (best < 0 || w > bw) {
                    best = p->f14;
                    *a = best;
                    *b = p->f18;
                    bw = w;
                    fl = u;
                }
            }
        }
    }
    G12Un *t = (G12Un *)tt();
    int i;
    if (t != 0 && (i = 0, 0 < t->count)) {
        do {
            for (p = t->lists[i]; p != 0; p = p->next) {
                int w;
                int k = p->f14;
                if (-1 < k && (w = ((Nd *)p)->wt(), best < 0 || w > bw)) {
                    best = p->f14;
                    fl = p->f10;
                    *a = best;
                    *b = p->f18;
                    bw = w;
                }
            }
            i++;
        } while (i < t->count);
    }
    if ((fl & 0x1000000) != 0) {
        *c = *a;
        *d = *b;
        *a = sa;
        *b = sb;
        return;
    }
    *c = -1;
    *d = 0;
}
#else
#include "../../include/lom/game/core/engine.h"
struct Nd {
    int wt();
};
struct Self {
    
    char *tt();
    void army_helper_5284c0(int *a, int *b, int *c, int *d);
};
struct Tt {
    char pad[0x2c];
};
void Self::army_helper_5284c0(int *a, int *b, int *c, int *d)
{
    char *self = (char *)this;
    int best = -1;
    int bw = 0;
    *a = -1;
    *b = 0;
    char *p = PF(self, char *, 0x18);
    unsigned fl = 0;
    int sa = -1;
    int sb = 0;
    for (; p != 0; p = PF(p, char *, 0x1c)) {
        int k = PF(p, int, 0x14);
        if (-1 < k) {
            int w = ((Nd *)p)->wt();
            unsigned u = PF(p, unsigned, 0x10);
            if ((u & 0x2000000) != 0) {
                sa = PF(p, int, 0x14);
                sb = PF(p, int, 0x18);
            } else {
                if (best < 0 || w > bw) {
                    best = PF(p, int, 0x14);
                    *a = best;
                    *b = PF(p, int, 0x18);
                    bw = w;
                    fl = u;
                }
            }
        }
    }
    char *t = tt();
    int i;
    if (t != 0 && (i = 0, 0 < PF(t, int, 0x44))) {
        int *q = (int *)(t + 0x2c);
        do {
            for (p = (char *)*q; p != 0; p = PF(p, char *, 0x1c)) {
                int w;
                int k = PF(p, int, 0x14);
                if (-1 < k && (w = ((Nd *)p)->wt(), best < 0 || w > bw)) {
                    best = PF(p, int, 0x14);
                    fl = PF(p, unsigned, 0x10);
                    *a = best;
                    *b = PF(p, int, 0x18);
                    bw = w;
                }
            }
            i++;
            q++;
        } while (i < PF(t, int, 0x44));
    }
    if ((fl & 0x1000000) != 0) {
        *c = *a;
        *d = *b;
        *a = sa;
        *b = sb;
        return;
    }
    *c = -1;
    *d = 0;
}
#endif
