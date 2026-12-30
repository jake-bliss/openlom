#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#ifdef __LP64__
struct SlotM : Slot4c {
    int m2() __asm__("__ZN7T52282010obj_522820Ev");
};
struct ArmySl : ArmyA {
    int army_slot_4209c0();
};
int ArmySl::army_slot_4209c0()
{
    return ((SlotM *)&slots[f50])->m2();
}
#else
struct SlotM : Slot4c {
    void m2();
};
struct ArmySl : ArmyA {
    void army_slot_4209c0();
};
void ArmySl::army_slot_4209c0()
{
    ((SlotM *)&slots[cur])->m2();
}
#endif
