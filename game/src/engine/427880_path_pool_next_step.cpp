#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
int G1CRuns::path_pool_next_step(int *pos, int clear)
{
    if (*pos < 0)
        return 8;
    unsigned char *c = p + *pos;
    int b = *c;
    if (clear)
        *c = 0x10;
    if (b & 8)
        *pos = -1;
    else
        (*pos)++;
    return b & 7;
}
