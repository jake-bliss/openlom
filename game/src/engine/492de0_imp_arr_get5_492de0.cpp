#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
void *G6ImpArr::f492de0(int i)
{
    G6Imp *s = graphic_slot_at(i);
    if (s == 0)
        return 0;
    if (s->kind != 5)
        return 0;
    return s->p;
}
