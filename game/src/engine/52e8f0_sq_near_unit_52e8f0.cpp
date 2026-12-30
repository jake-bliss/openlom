#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
struct D2Zm : G12Z6 {
    int sq_near_unit(int x, int y, int flag);
};
struct D2Cb8 : G12Cb {
    void f429110(int a, int b) __asm__("__lom_abi_fea68bfbf5");
};
extern float g_54e9fc;
int D2Zm::sq_near_unit(int x, int y, int flag)
{
    G12Un48 *t = 0;
    int i;
    int *p;
    int k = ((Map *)&g_5ae958)->id_at(x, y, 0);
    if (k > 0)
        t = (G12Un48 *)((G12Cb *)&g_5aa12c)->f482ac0(k, 0);
    if (t != 0) {
        for (i = 0, p = &f18[0]; i < 0x1e; i++, p += 3) {
            G12Un48 *u = ((G12Cb *)&g_5aa12c)->f485080(*p, 0x2f);
            if (u != 0 && u->f48 == f00 && u->f48 == t->f48 && u->f28 != t->f28) {
                ((Map *)&g_5ae958)->map_loc_at_screen(x, y);
                if (((Map *)&g_5ae958)->euclid(u->f1c, t->f1c) <= g_54e9fc) {
                    if (flag != 0)
                        ((D2Cb8 *)&g_5aa12c)->f429110(u->f28, t->f28);
                    return 1;
                }
            }
        }
        return 0;
    }
    return 0;
}
