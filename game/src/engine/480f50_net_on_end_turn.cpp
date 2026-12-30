#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern int g_5aeef4;
int G5Gs::net_on_end_turn(int *p)
{
    g_5aeef4 = 1;
    return turn_end_for_player(*p);
}
