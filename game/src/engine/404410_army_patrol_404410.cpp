#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/army_order.h"
struct __attribute__((aligned(8))) Pt {
    int x; char lom_gap_0[4]; int  y;
};
struct Pth {
    void f4074b0(Pt *) __asm__("__ZN10Iter4074b020army_path_next_pointEP5Pair2");
};
struct ArmyH : ArmyUnit {
    void army_patrol_404410(Entity *a);
    int f403780(int) __asm__("__lom_abi_b59a4afc61");
    void f407fd0(Entity *, LOM_VPI, int, int, int, int) __asm__("__ZN6ArmyAi16army_step_towardEP4Ent7P6Entityijii");
};
void ArmyH::army_patrol_404410(Entity *a)
{
    Pt p;
    if (a->location == ((ArmyOrder *)this)->dest) {
        if (f403780(a->id) >= 0) {
            ((Pth *)((ArmyOrder *)this)->path)->f4074b0(&p);
            lom_cst(8, &(((ArmyOrder *)this)->dest),  (g_state.map.loc_index(p.x, p.y)));
            lom_cst(8, &(((ArmyOrder *)this)->kind),  (8));
            return;
        }
    } else {
        int dr = g_state.map.direction(a->location, ((ArmyOrder *)this)->dest);
        int d = g_state.map.chebyshev(a->location, ((ArmyOrder *)this)->dest);
        if (g_state.map.map_loc_free_for_terrain_mask(((ArmyOrder *)this)->dest, PF(a, int, 168)) == 0 && d < 3) {
            if (f403780(a->id) >= 0) {
                ((Pth *)((ArmyOrder *)this)->path)->f4074b0(&p);
                lom_cst(8, &(((ArmyOrder *)this)->dest),  (g_state.map.loc_index(p.x, p.y)));
                lom_cst(8, &(((ArmyOrder *)this)->kind),  (8));
            }
            ((ArmyUnit *)this)->army_helper_401730(a);
            return;
        }
        f407fd0(a, 0, d, dr, 0, ((ArmyOrder *)this)->dest);
    }
}
