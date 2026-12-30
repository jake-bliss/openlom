#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8Ar::quest_list_find(int v)
{
    int *p = data;
    if (p != 0) {
        int n = cnt;
        int i = 0;
        if (0 < n) {
            do {
                if (*p == v)
                    return i;
                i++;
                p += 2;
            } while (i < n);
        }
    }
    return -1;
}
