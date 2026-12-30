#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
unsigned G6Sd::f493f80()
{
    G6Imp *s = imp_table.graphic_slot_at(id);
    if (s == 0)
        return (unsigned)s;
    return s->f493520();
}
