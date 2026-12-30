#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Q {
    int a() __asm__("__ZN5G12Sl14unit_is_leaderEv");
    int b() __asm__("__ZN4G9En7f4e8bc0Ev");
};
struct ArmyH : ArmyA {
    int army_helper_409b90();
};
int ArmyH::army_helper_409b90()
{
    Q *s = (Q *)&PF(this, char, 384);
    return s->a() && s->b() == 1;
}
