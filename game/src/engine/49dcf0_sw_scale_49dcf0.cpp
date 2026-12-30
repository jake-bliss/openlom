#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6Sw::f49dcf0(int a, int b)
{
    int c = imp_player_direction_count();
    int r = (c * a + (b >> 1)) / b;
    if (r >= c)
        r -= c;
    return r;
}
