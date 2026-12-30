#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders_classes.h"
extern int g_579080;
extern "C" void lom_sdtor_BldgC(void *, unsigned) __asm__("__ZN4Self20building_scalar_dtorEj");
void BldgC::scalar_dtor_slot(unsigned lom_fl) { lom_sdtor_BldgC(this, lom_fl); }
BldgC::~BldgC()
{
    g_579080 -= 0x94;
    lom_delete(o48);
}

__asm__(".weak_definition __ZTV5BldgC");
