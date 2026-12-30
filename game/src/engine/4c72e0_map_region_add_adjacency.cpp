#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
struct G9Nd {
    short a, b;
    G9Nd *next;
};
int G9Ob::map_region_add_adjacency(int a, int b)
{
    G9Nd *cand = 0;
    G9Nd *candPrev = 0;
    G9Nd *prev = 0;
    G9Nd *cur = LOM_I2P(G9Nd *, w198);
    while (cur != 0) {
        int i = 0;
        do {
            if (b == cur->b) {
                if (a == cur->a)
                    return 1;
                if (cand == 0) {
                    cand = cur;
                    candPrev = prev;
                }
            }
            i++;
        } while (i < 8);
        prev = cur;
        cur = cur->next;
    }
    G9Nd *n = (G9Nd *)eng_dbg_alloc(LOM_SZ(8, (int)sizeof(G9Nd)), eng_dbg_file, 0x3ef, 0);
    if (n == 0)
        return 0;
    n->a = (short)a;
    n->b = (short)b;
    n->next = cand;
    if (candPrev == 0) {
        if (w198 != 0)
            n->next = LOM_I2P(G9Nd *, w198);
        w198 = LOM_P2I(n);
        return 1;
    }
    candPrev->next = n;
    return 1;
}
