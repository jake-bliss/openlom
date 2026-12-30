#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
extern "C" void lom_sdtor_G6Sw(void *, unsigned) __asm__("__ZN5G7Imp22imp_player_scalar_dtorEh");
void G6Sw::scalar_dtor_slot(unsigned lom_fl) { lom_sdtor_G6Sw(this, lom_fl); }
G6Sw::~G6Sw()
{
    g_58372c -= 0x40;
    imp_player_release_surface();
}
