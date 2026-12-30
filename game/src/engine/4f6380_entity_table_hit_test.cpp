#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern int g_573300, g_573304, g_573308;
struct R6L {
    void *o;
    int z, l, t, r, b;
};
struct El {
    virtual int v0();
    virtual int v1(int, int);
    virtual int v2(int, int);
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int v14();
    virtual int v15();
    virtual int v16();
    virtual int v17();
    virtual int v18(int *);
};
struct Self {
    int entity_table_hit_test(int x, int y, int tag);
};
int Self::entity_table_hit_test(int x, int y, int tag)
{
    char *self = (char *)this;
    if (PF(self, int, 24) == 0)
        return -1;
    int i = PF(self, int, 40);
    int bestd = 999;
    int bw = 999;
    int bh = 999;
    int best = -1;
    R6L rc;
    rc.o = this;
    bool bp = false;
    while (--i >= 0) {
#define E1 ((PF(self, El **, 0xc))[i])
        if ((tag < 0 || (*(int *)((char *)(((PF(self, El **, 24))[i])) + (8))) == tag) && ((PF(self, El **, 24))[i])->v2(x, y) != 0) {
            int f = ((PF(self, El **, 24))[i])->v1(x, y);
            if (((PF(self, El **, 24))[i])->v18(&rc.l) != 0) {
                bool p = f != 0;
                int w = rc.r - rc.l + 1;
                int h = rc.b - rc.t + 1;
                int dx = (w >> 1) - x + rc.l;
                int dy = (h >> 1) - y + rc.t;
                int d = dx * dx + dy * dy;
                bool take = false;
                rc.z = 0;
                if (best < 0)
                    take = true;
                else if (bp < p)
                    take = true;
                else if (bp == p) {
                    if (g_573300 + d < bestd)
                        take = true;
                    else if (d - g_573300 <= bestd) {
                        int a = (g_573304 + w) * (g_573308 + h);
                        take = true;
                        if (bh * bw - a == 0 || bh * bw < a)
                            take = false;
                    }
                }
                self = (char *)rc.o;
                if (take) {
                    best = i;
                    bestd = d;
                    bw = w;
                    bh = h;
                    bp = p;
                }
            }
        }
    }
    if (best < 0)
        return best;
    return ((Entity *)((PF(self, El **, 24))[best]))->id;
}
