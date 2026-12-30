#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
G6Imp *G6ImpArr::graphic_slot_at(int i)
{
    if (i < 0 || i >= cnt)
        return 0;
    return p ? p + i : 0;
}
