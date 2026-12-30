#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6ImpQ::graphic_height()
{
    G5Rect r;
    this->graphic_bounds(&r, 0, 0);
    return r.b - r.t;
}
