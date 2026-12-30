#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
G6ImpArr *G6ImpArr::graphic_table_ctor()
{
    p = 0;
    graphic_table_allocate(2000);
    return this;
}
