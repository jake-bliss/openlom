#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6Sa::formation_set_is_valid(int i)
{
    if (i >= 0 && i < n)
        return 1;
    return 0;
}
