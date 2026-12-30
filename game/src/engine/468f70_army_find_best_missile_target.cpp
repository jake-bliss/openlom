#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/army_unit.h"
struct G3KU {
    int f468df0() __asm__("__ZN7G3KUnit17unit_class_468df0Ev");
    int f407d50() __asm__("__ZN4G1BT32combat_unit_blocked_flags_407d50Ev");
    int f506110(G3KU *) __asm__("__ZN5G11Ah24army_flag29_clear_506110EP5G11Ag");
};
struct G3KSelf : ArmyUnit {
    int army_find_best_missile_target();
};
extern EntityTable map_entity_table;
extern Map g_5ae958;
extern int g_5ae998;
extern int map_entity_high_index;
int G3KSelf::army_find_best_missile_target()
{
    int lo = g_5ae998;
    int hi = map_entity_high_index;
    int lim = f420600();
    int bi = -1;
    lom_iptr bu;
    int bd;
    for (; lo <= hi; lo++) {
        G3KU *u = (G3KU *)map_entity_table.get(lo);
        if (u && PF(u, int, 8) == 0) {
            int c = u->f468df0();
            if (PF(u, int, 144) != owner && c >= 0 && c <= 4 && !u->f407d50() && ((G3KU *)this)->f506110(u)) {
                int d = g_5ae958.chebyshev(PF(u, int, 56), location);
                if (d <= lim) {
                    if (bi == -1) {
                        bu = LOM_P2I(u); bi = lo; bd = d;
                    } else {
                        int c1 = u->f468df0();
                        int c2 = (LOM_I2P(G3KU *, bu))->f468df0();
                        if (c1 < c2 || (c1 == c2 && d < bd)) {
                            bu = LOM_P2I(u); bi = lo; bd = d;
                        }
                    }
                }
            }
        }
    }
    return bi;
}
