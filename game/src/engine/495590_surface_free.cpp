#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
#pragma intrinsic(strlen)
void G6Pl::surface_free()
{
    if (a0 != 0 && (flags & 1) != 0) {
        surface_memory_bytes -= pitch * h;
        ENG_FREE(LOM_I2P(void *, a0));
    }
    if (z18 != 0 && a0 != 0 && (flags & 8) != 0)
        ddraw_check_result(z18->Unlock(LOM_I2P(void *, a0)), "m_surf->Unlock((LPVOID)m_ptr)");
    if (z1c != 0) {
        surface_memory_bytes -= strlen(z1c);
        ENG_FREE(z1c);
        z1c = 0;
    }
    surface_clear_fields();
}
