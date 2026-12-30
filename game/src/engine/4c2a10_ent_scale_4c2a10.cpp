#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern float g_54dcd4, g_54dcd8, g_54dcdc;
int G8Ent::f4c2a10(int x)
{
    float f = 0;
    if (army_has_prisoners() == 1 && army_prisoners_unconscious() == 1)
        f = g_54dcd4;
    if (G2C(unsigned, 96) & 0x20000000)
        f -= g_54dcd8;
    f -= g_54dcdc;
    return (int)(f * x);
}
