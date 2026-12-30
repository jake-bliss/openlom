#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int G7Map::map_loc_in_player_sight(int a, int b)
{
    G7Tb4 *t = (G7Tb4 *)((char *)this + (40));
    G7Ob3 *o = t->f4fbf80(b, 0);
    if (o == 0)
        return 0;
    do {
        int r = o->v14();
        if (r != 0 && chebyshev(o->w1c, a) <= r) {
            float f = euclid(o->w1c, a);
            if ((int)(f - const_neg_half_double) <= r)
                return 1;
        }
        o = t->f4fbf80(b, o);
    } while (o != 0);
    return (int)o;
}
