#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#ifdef __LP64__
#include "../../include/lom/lp64.h"
struct Lom528Fig { int hp, pad; };
#endif
void G12Sl::unit_set_hit_points(int v)
{
    int rem = f04 - v;
    rem = ((rem <= 0) - 1) & rem;
    G12Un *u = unit_get_figure_group();
    if (u != 0) {
        int n;
        int i = u->count - 1;
        if (i >= 0) {
#ifdef __LP64__
            Lom528Fig *p = LOM_I2P(Lom528Fig *, LOM_P2I(u->amt)) + i;
            n = i + 1;
            do {
                if (p->hp < 0)
                    p->hp = 0;
                int x = p->hp;
                if (rem > x) {
                    rem -= x;
                    p->hp = 0;
                } else {
                    x -= rem;
                    rem = 0;
                    p->hp = x;
                }
                if (p->hp == 0 && 0 < i && u->count == n)
                    u->count--;
                i--;
                p--;
                n--;
            } while (i >= 0);
#else
            int *p = &((int *)u)[5 + i];
            n = i + 1;
            do {
                if (*p < 0)
                    *p = 0;
                int x = *p;
                if (rem > x) {
                    rem -= x;
                    *p = 0;
                } else {
                    x -= rem;
                    rem = 0;
                    *p = x;
                }
                if (*p == 0 && 0 < i && u->count == n)
                    u->count--;
                i--;
                p--;
                n--;
            } while (i >= 0);
#endif
        }
    }
    f04 = v;
}
