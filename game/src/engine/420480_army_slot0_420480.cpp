#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#ifdef __LP64__
struct SlotM : Slot4c {
    int m2() __asm__("__ZN5Sl52627unit_get_hit_recovery_ticksEv");
};
struct ArmySl : ArmyA {
    int army_slot0_420480();
};
int ArmySl::army_slot0_420480()
{
    return ((SlotM *)&slots[0])->m2();
}
#else
struct SlotM : Slot4c {
    void m2();
};
struct ArmySl : ArmyA {
    void army_slot0_420480();
};
void ArmySl::army_slot0_420480()
{
    ((SlotM *)&slots[0])->m2();
}
#endif
