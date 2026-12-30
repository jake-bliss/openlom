#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#include "../../include/lom/lp64.h"
struct D2Zn : G12Z6 {
    int sq_near(int x, int y, int flag);
};
struct D2Cb9 : G12Cb {
#ifdef __LP64__
    static void f449ab0(lom_uptr u, int v) __asm__("__Z28net_send_do_special_buildingP6G2rEnti");
#else
    void f449ab0(unsigned u, int v);
#endif
};
extern float g_54e9f8;
int D2Zn::sq_near(int x, int y, int flag)
{
    int i;
    int *p;
    for (i = 0, p = &f18[0]; i < 0x1e; i++, p += 3) {
        G12Un48 *u = ((G12Cb *)&g_5aa12c)->f485080(*p, 0x2f);
        if (u != 0 && u->f48 == f00) {
            int d = ((Map *)&g_5ae958)->map_loc_at_screen(x, y);
            if (((Map *)&g_5ae958)->euclid(u->f1c, d) <= g_54e9f8) {
                if (flag != 0) {
                    lom_uptr w = ((G12Cb *)&g_5aa12c)->f482ac0(((int *)this)[(i + 2) * 3], 2);
                    if (w != 0)
                        ((D2Cb9 *)&g_5aa12c)->f449ab0(w, d);
                }
                return 1;
            }
        }
    }
    return 0;
}
