#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
G6Pl::G6Pl(int w_, int h_)
{
    surface_memory_bytes += 0x20;
    surface_clear_fields();
    surface_allocate(w_, h_, 0);
}
