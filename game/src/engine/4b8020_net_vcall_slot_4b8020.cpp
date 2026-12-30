#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8Cn::f4b8020(int a, int b)
{
    if (G2C(G8N *, 19248) != 0 && G2C(G8N *, 19248)->net_computer_slot_by_id(b) != 0)
        return G2C(G8N *, 19248)->v20(a, b);
    return 0;
}
