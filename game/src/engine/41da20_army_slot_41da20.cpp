#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#ifdef __LP64__
#define SLOT_RET char *
#define SLOT_TAIL return
#else
#define SLOT_RET void
#define SLOT_TAIL
#endif
struct SlotM : Slot4c {
    SLOT_RET m() __asm__("__ZN1T16army_helper_nameEv");
};
struct ArmySl : ArmyA {
    SLOT_RET army_slot_41da20();
};
SLOT_RET ArmySl::army_slot_41da20()
{
    SLOT_TAIL ((SlotM *)&slots[f50])->m();
}
