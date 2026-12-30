#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
void *G6ImpArr::graphic_get_imp_player(int i)
{
    G6Imp *s = graphic_slot_at(i);
    if (s == 0)
        return 0;
    if (s->kind != 14)
        return 0;
    return s->p;
}
