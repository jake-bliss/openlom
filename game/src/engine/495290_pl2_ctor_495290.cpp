#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
G6Pl2::G6Pl2(lom_iptr a)
{
    surface_memory_bytes += 0x20;
    surface_clear_fields();
    f495370(a);
}
