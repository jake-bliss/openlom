#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
struct G9Nd {
    short a, b;
    G9Nd *next;
};
short *G9Ob::f4c7150(short *np, unsigned mask)
{
    G9Nd *base = (G9Nd *)np;
    if (base != 0) {
        short key = base->b;
        G9Nd *n = base->next;
        if (n != 0) {
            while (key == n->b) {
                int s = n->a;
                map_get();
                if (mask & ((G9Ct *)map_get())->f4a4c50(s))
                    return (short *)n;
                n = n->next;
                if (n == 0)
                    return 0;
            }
        }
    }
    return 0;
}
