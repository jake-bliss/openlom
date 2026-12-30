#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8Tn::player_set_bar_imps(int a, int b)
{
    G2C(int, 5912) = a;
    G2C(int, 5916) = b;
    return 1;
}
