#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8Cn::net_count_players_with_leader()
{
    int n = 0;
    int i = 0;
    do {
        if (f4b6030(i) >= 0)
            n++;
        i++;
    } while (i < 16);
    return n;
}
