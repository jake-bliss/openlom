#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders_classes.h"
extern int army_memory_bytes;
extern "C" void lom_sdtor_ArmyC(void *, unsigned) __asm__("__ZN4Self16army_dtor_419cd0Ej");
void ArmyC::scalar_dtor_slot(unsigned lom_fl) { lom_sdtor_ArmyC(this, lom_fl); }
ArmyC::~ArmyC()
{
    volatile int n = unit_count;
    lom_delete(p58c);
    lom_delete(p598);
    army_memory_bytes -= 0x5dc;
}

__asm__(".weak_definition __ZTV5ArmyC");
