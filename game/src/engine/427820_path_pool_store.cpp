#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/direct.h"
int G1CRuns::path_pool_store(G1CRunRec *r)
{
    int at = path_pool_find_free_run(r->n);
    if (at < 0) {
        OutputDebugStringA(g_555d54);
        return -1;
    }
    int i;
    for (i = 0; i < r->n; i++)
        p[i + at] = r->bytes[i];
    p[i + at - 1] |= 8;
    return at;
}
