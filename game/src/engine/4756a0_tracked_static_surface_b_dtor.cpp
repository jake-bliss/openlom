#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#if 0
extern char lom_pl_583288[];
#define g_583288 (*(G4CObj95 *)lom_pl_583288)
#endif
void __cdecl tracked_static_surface_b_dtor()
{
    surface_memory_bytes -= 0x20;
    g_583288.surface_free();
}
