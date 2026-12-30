#include "../../include/lom/unit.h"
struct G11Ac {
    int a, b, c, d, e, f, g, h;
    int history_event_merge(G11Ac *o);
};
int G11Ac::history_event_merge(G11Ac *o)
{
    if (a == o->a && b == o->b && c == o->c) {
        e = o->e;
        f = f + o->f;
        g = g + o->g;
        h = h + 1;
        return 1;
    }
    return 0;
}
