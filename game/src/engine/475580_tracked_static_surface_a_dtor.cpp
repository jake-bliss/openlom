#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
void __cdecl tracked_static_surface_a_dtor()
{
    surface_memory_bytes -= 0x20;
    g_5832a8.surface_free();
}
