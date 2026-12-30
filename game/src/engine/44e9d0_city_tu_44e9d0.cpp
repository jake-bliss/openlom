#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders_classes.h"
extern int g_5792b0;
void __cdecl city_free_4530e0(City *) __asm__("__Z18city_release_chainP10ChainOwner");
extern "C" void lom_sdtor_City(void *, unsigned) __asm__("__ZN7T452c2016city_scalar_dtorEj");
void City::scalar_dtor_slot(unsigned lom_fl) { lom_sdtor_City(this, lom_fl); }
City::~City()
{
    g_5792b0 -= 0x34c;
    lom_delete(o44);
    city_free_4530e0(this);
}

__asm__(".weak_definition __ZTV4City");
