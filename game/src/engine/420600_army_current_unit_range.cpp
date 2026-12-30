#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#ifdef __LP64__
struct SlotM : Slot4c {
    int m2() __asm__("__ZN5Sl52622unit_get_missile_rangeEv");
};
struct ArmySl : ArmyA {
    int army_current_unit_range();
};
int ArmySl::army_current_unit_range()
{
    return ((SlotM *)&slots[f50])->m2();
}
#else
struct SlotM : Slot4c {
    void m2();
};
struct ArmySl : ArmyA {
    void army_current_unit_range();
};
void ArmySl::army_current_unit_range()
{
    ((SlotM *)&slots[cur])->m2();
}
#endif
