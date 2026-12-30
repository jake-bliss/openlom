#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8Ar::quest_list_set_status(int i, char c)
{
    G8Qb *q = (G8Qb *)quest_list_at(i);
    if (q != 0) {
        q->quest_state_set_status(c);
        return 1;
    }
    return 0;
}
