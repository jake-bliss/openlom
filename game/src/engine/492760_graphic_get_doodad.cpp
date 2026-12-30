#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
G6Pl4 *G6ImpArr::graphic_get_doodad(int i)
{
    G6Imp *s = graphic_slot_at(i);
    if (s == 0)
        return 0;
    if (s->kind != 4)
        return 0;
    return (G6Pl4 *)s->p;
}
