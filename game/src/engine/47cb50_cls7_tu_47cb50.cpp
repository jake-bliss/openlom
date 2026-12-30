#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders_classes.h"
extern int g_583410;
extern "C" void lom_sdtor_Cls7(void *, unsigned) __asm__("__ZN7T47e99020follower_scalar_dtorEj");
void Cls7::scalar_dtor_slot(unsigned lom_fl) { lom_sdtor_Cls7(this, lom_fl); }
Cls7::~Cls7()
{
    g_583410 -= 0xc4;
    cleanup();
}

__asm__(".weak_definition __ZTV4Cls7");
