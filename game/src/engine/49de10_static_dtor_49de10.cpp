#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#if 0
extern char lom_pl_5836f8[];
#define g_5836f8 (*(G6Pl *)lom_pl_5836f8)
#endif
void __cdecl static_dtor_49de10(void)
{
    if ((g_5836cc & 1) == 0) {
        g_5836cc |= 1;
        surface_memory_bytes -= 0x20;
        g_5836f8.surface_free();
    }
}
