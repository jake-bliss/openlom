#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
int G1CRuns::path_pool_release_path(int *pos)
{
    for (int i = *pos; i < size; i++) {
        if (p[i] & 8) {
            p[i] = 0x10;
            break;
        }
        p[i] = 0x10;
    }
    *pos = -1;
    return -1;
}
