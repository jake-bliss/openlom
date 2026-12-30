#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders_classes.h"
extern int army_memory_bytes;
ArmyC::ArmyC(int owner) : c0(0)
{
    army_memory_bytes += 0x5dc;
    init();
    lom_cst(8, &(f48),  (owner));
}
