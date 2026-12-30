#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
void *G6ImpArr::graphic_get_crop(int i)
{
    G6Imp *s = graphic_slot_at(i);
    if (s == 0)
        return 0;
    if (s->kind != 15)
        return 0;
    return s->p;
}
