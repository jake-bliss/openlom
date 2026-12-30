#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6ImpArr::graphic_free_index(int i)
{
    if (i >= 0 && i < cnt && p != 0) {
        p[i].graphic_slot_release();
        return 1;
    }
    return 0;
}
