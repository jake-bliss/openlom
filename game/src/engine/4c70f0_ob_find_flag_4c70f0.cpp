#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
struct G9Nd {
    short a, b;
    G9Nd *next;
};
short *G9Ob::f4c70f0(int key, unsigned mask)
{
    G9Nd *n = LOM_I2P(G9Nd *, w198);
    if (n != 0) {
        while (n != 0 && key != n->b)
            n = n->next;
        if (n != 0) {
        top:
            if (key == n->b) {
                short s = n->a;
                map_get();
                G9Ct *c = (G9Ct *)map_get();
                unsigned r = c->f4a4c50(s);
                if (mask & r)
                    return (short *)n;
                n = n->next;
                if (n != 0)
                    goto top;
            }
        }
    }
    return (short *)n;
}
