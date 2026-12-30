#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_order.h"
struct Q {
    int m(int, int *) __asm__("__ZN5G12Sl19unit_get_attr_totalElPi");
    void e(Entity *) __asm__("__ZN5ArmyH18army_helper_401730EP6Entity");
};
struct ArmyH : ArmyA {
    int army_helper_4094d0(Entity *a, Entity *b);
};
int ArmyH::army_helper_4094d0(Entity *a, Entity *b)
{
    Entity *x = a;
    int v1;
    if (g_state.f47c9e0_call(x->owner) && ((ArmyOrder *)this)->kind != 0x12 && ((Q *)&PF(x, char, 384))->m(1, &v1) && ((Q *)&PF(b, char, 384))->m(2, (int *)&a) && (int)a >= v1) {
        ((Q *)this)->e(x);
        lom_cst(8, &(((ArmyOrder *)this)->kind),  (0x12));
        return 1;
    }
    return 0;
}
