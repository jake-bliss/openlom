#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
void __cdecl text_backup_static_dtor(void)
{
    if ((g_583630 & 1) == 0) {
        g_583630 |= 1;
        ENG_FREE(*(void **)&g_583640);
    }
}
