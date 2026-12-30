#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct D2Ac : ArmyC {
    int f420970() __asm__("__ZN4Self27army_can_move_any_directionEv");
    void f4117f0(int z) __asm__("__ZN5ArmyH14army_tu_4117f0Ej");
};
struct D2Se {
    void f415170(ArmyC *a, int v) __asm__("__ZN5ArmyU22army_copy_masked_unitsEPS_j");
};
struct D2Zs : GameState {
    int *sel_find_current_army() __asm__("__ZN4G12Z21sel_find_current_armyEv");
    int sel_get_current_unit_mask() __asm__("__ZN5G12Z525sel_get_current_unit_maskEv");
    int sq_can_act();
};
int D2Zs::sq_can_act()
{
    int *u;
    int v;
    int r;
    if (field_2e8 == 3)
        return 1;
    u = sel_find_current_army();
    if (u == 0)
        return 0;
    v = sel_get_current_unit_mask();
    if (v == 0)
        v = -1;
    ArmyC tmp;
    ((D2Se *)u)->f415170(&tmp, v);
    r = ((D2Ac *)&tmp)->f420970();
    ((D2Ac *)&tmp)->f4117f0(0);
    return r;
}
