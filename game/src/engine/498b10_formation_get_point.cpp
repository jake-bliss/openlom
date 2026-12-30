#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6Sl::formation_get_point(G6Ev *out, int i)
{
    if (i < 0 || i >= n)
        return 0;
    *out = e[i];
    return 1;
}
