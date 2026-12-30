#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_order.h"
struct Q {
    int a() __asm__("__ZN6ArmySl17army_slot0_420620Ev");
    int b() __asm__("__Z16gate_state_not_7v");
    void c(int) __asm__("__ZN5Ent4114army_set_stateEi");
    int g(Entity *, Entity *, int) __asm__("__lom_abi_cd91729c9a");
};
Entity *__stdcall helper402150(Entity *, int) __asm__("__Z24army_find_adjacent_enemyP6Entityi");
struct ArmyH : ArmyA {
    int army_helper_4022c0(Entity *a);
};
int ArmyH::army_helper_4022c0(Entity *a)
{
    Entity *e = helper402150(a, ((ArmyOrder *)this)->target);
    if (e == 0)
        return 0;
    if (((Q *)e)->a() && ((Q *)e)->b())
        return 0;
    int d = g_state.map.direction(a->location, e->location);
    if (((Q *)this)->g(a, e, d))
        ((Q *)a)->c(3);
    return 1;
}
