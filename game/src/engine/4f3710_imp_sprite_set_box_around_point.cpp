#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
void G10Ob::imp_sprite_set_box_around_point(int x, int y)
{
    G2C(int, 60) &= ~0x40;
    int l = x - 16;
    G2C(int, 44) = l;
    G2C(int, 52) = l + 32;
    int t = y - 16;
    G2C(int, 48) = t;
    G2C(int, 56) = t + 32;
}
