#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders_classes.h"
extern int g_5d2d60;
extern "C" void lom_sdtor_Cls50(void *, unsigned) __asm__("__ZN7T51139028tsprite_scalar_deleting_dtorEj");
void Cls50::scalar_dtor_slot(unsigned lom_fl) { lom_sdtor_Cls50(this, lom_fl); }
Cls50::~Cls50()
{
    g_5d2d60 -= 0x60;
    if (p58) {
        lom_delete(p58);
        p58 = 0;
    }
    delete[] arr50;
}
