#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
G6Pl::G6Pl(G6Dds *s)
{
    surface_memory_bytes += 0x20;
    surface_clear_fields();
    surface_lock(s, 0);
}
