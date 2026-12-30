#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_G9Ct.h"
#include "../../include/lom/types/army_order.h"
#ifdef __LP64__
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
#endif
struct Qs : G9Ct {
};
struct ArmyH : ArmyA {
    void army_order_move_and_face(Entity *a);
    void f407fd0(Entity *, LOM_VPI, int, int, int, int) __asm__("__ZN6ArmyAi16army_step_towardEP4Ent7P6Entityijii");
};
#define REST \
    ((Entity *)a)->army_get_group_info(&l4, &l8, &l9, &dir); \
    if (PF(a, int, 0x44) != dir && dir >= 0 && dir <= 7) { \
        ((Entity *)a)->army_turn_toward(dir); \
        return; \
    } \
    ((ArmyUnit *)this)->army_end_order_and_hold_here(a); \
    return;
void ArmyH::army_order_move_and_face(Entity *a)
{
    int l4, l8;
    char l9, dir;
#ifdef __LP64__
    lom_dbg_tn("astep", lom_cld ( 8 , & ( a->location) ) , ( lom_cld ( 8 , & ((ArmyOrder *)this)->dest )), 0, 0);
#endif
    if (a->location == ((ArmyOrder *)this)->dest) {
        ((Entity *)a)->army_get_group_info(&l4, &l8, &l9, &dir); if (PF(a, int, 136) != dir && dir >= 0 && dir <= 7) { ((Entity *)a)->army_turn_toward(dir); return; } ((ArmyUnit *)this)->army_end_order_and_hold_here(a); return;
    }
    int d = g_state.map.chebyshev(a->location, ((ArmyOrder *)this)->dest);
    int dr = g_state.map.direction(a->location, ((ArmyOrder *)this)->dest);
    int r = ((Qs *)&g_state.map)->map_loc_free_for_terrain_mask(((ArmyOrder *)this)->dest, PF(a, int, 168));
    if (r == 0 && d < 3) {
        ((Entity *)a)->army_get_group_info(&l4, &l8, &l9, &dir); if (PF(a, int, 136) != dir && dir >= 0 && dir <= 7) { ((Entity *)a)->army_turn_toward(dir); return; } ((ArmyUnit *)this)->army_end_order_and_hold_here(a); return;
    }
    f407fd0(a, 0, d, dr, 0, ((ArmyOrder *)this)->dest);
}
