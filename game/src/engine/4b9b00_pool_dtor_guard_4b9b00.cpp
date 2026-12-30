#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern char g_58446c[];
extern unsigned char sprite_effect_palette_pool_init_flags;
void pool_dtor_guard_4b9b00(void)
{
    if ((sprite_effect_palette_pool_init_flags & 1) == 0) {
        sprite_effect_palette_pool_init_flags |= 1;
        ((G8Pool *)&g_58446c)->f4b98f0();
    }
}
