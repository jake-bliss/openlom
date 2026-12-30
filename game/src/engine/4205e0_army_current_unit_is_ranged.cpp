#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#ifdef __LP64__
struct SlotM : Slot4c {
    int m2() __asm__("__ZN5G11Id10bit_521eb0Ev");
};
struct ArmySl : ArmyA {
    int army_current_unit_is_ranged();
};
int ArmySl::army_current_unit_is_ranged()
{
    return ((SlotM *)&slots[f50])->m2();
}
#else
struct SlotM : Slot4c {
    void m2();
};
struct ArmySl : ArmyA {
    void army_current_unit_is_ranged();
};
void ArmySl::army_current_unit_is_ranged()
{
    ((SlotM *)&slots[cur])->m2();
}
#endif
