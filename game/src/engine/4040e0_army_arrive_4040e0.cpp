#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/army_order.h"
struct Qm {
    int f4a9a60(int *, int) __asm__("__ZN3Map12get_flagwordEPji");
    int f4a9a90(int, int) __asm__("__ZN4Army12army_dir_bitEij");
    int map_loc_free_for_terrain_mask(int, int) __asm__("__ZN4G9Ct29map_loc_free_for_terrain_maskEij");
    int f4a6d70(Entity *, int) __asm__("__ZN3Map6unlinkEP6Entityi");
    int f4073f0(Entity *, int) __asm__("__ZN5ArmyH18army_helper_4073f0EP6Entityi");
};
struct ArmyH : ArmyUnit {
    void army_arrive_4040e0(Entity *a);
    void f407fd0(Entity *, LOM_VPI, int, int, int, int) __asm__("__ZN6ArmyAi16army_step_towardEP4Ent7P6Entityijii");
};
void ArmyH::army_arrive_4040e0(Entity *a)
{
    int out;
    Qm *m = (Qm *)&g_state.map;
    if (m->f4a9a60(&out, a->location) != 0 && m->f4a9a90(a->owner, out) != 0) {
        ((ArmyUnit *)this)->army_reset_order_to_idle(a);
        lom_cst(8, &(a->flags),  (a->flags | 0x400));
        Entity *e = ((EntityTable *)&g_state.map.table)->get(a->id);
        if (e == 0)
            return;
        m->f4a6d70(e, a->location);
        return;
    }
    int dr, d;
    if (a->location == ((ArmyOrder *)this)->dest)
        goto rest;
    dr = g_state.map.direction(a->location, ((ArmyOrder *)this)->dest);
    d = g_state.map.chebyshev(a->location, ((ArmyOrder *)this)->dest);
    if (m->map_loc_free_for_terrain_mask(((ArmyOrder *)this)->dest, PF(a, int, 168)) == 0) {
rest:
        int n = m->f4073f0(a, ((ArmyOrder *)this)->dest);
        if (n == -1) {
            ((ArmyUnit *)this)->army_strike_403a90_2(a);
            return;
        }
        lom_cst(8, &(((ArmyOrder *)this)->dest),  (n));
    } else {
        f407fd0(a, 0, d, dr, 0, ((ArmyOrder *)this)->dest);
    }
}
