#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
void G8Ar::quest_list_push(int *s)
{
    int *src = s;
    int n = cnt;
    int *d = data;
    d[n * 2] = src[0];
    d[n * 2 + 1] = src[1];
    cnt = cnt + 1;
}
