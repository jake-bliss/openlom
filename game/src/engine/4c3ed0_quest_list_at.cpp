#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int *G8Ar::quest_list_at(int i)
{
    if (i >= 0 && i < cnt && data != 0)
        return data + i * 2;
    return 0;
}
