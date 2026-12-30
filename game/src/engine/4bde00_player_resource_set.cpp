#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8Tn::player_resource_set(int i, int kind, int v)
{
    int *p = player_resource_ptr(i, kind);
    if (p == 0)
        return 0;
    *p = v;
    return 1;
}
