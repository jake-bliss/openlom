#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
struct G9Nd {
    short a, b;
    G9Nd *next;
};
void G9Ob::map_region_free_neighbor_list()
{
    G9Nd *n = LOM_I2P(G9Nd *, w198);
    while (n != 0) {
        G9Nd *p = n;
        n = n->next;
        if (p != 0)
            eng_dbg_free(p, eng_dbg_file, 0x3eb, 0);
    }
    w198 = 0;
}
