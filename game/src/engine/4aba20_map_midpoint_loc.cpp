#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#ifdef __LP64__
extern "C" int _ZN5G7Map16map_midpoint_locEii(G7Map *m, int a, int b);
extern "C" int _ZN5G7Map16map_midpoint_locEii(G7Map *m, int a, int b)
{
    int w = m->lw;
    m->map_wrapped_midpoint(a % w, a / w, b % w, b / w, &a, &b);
    return m->loc_index(a, b);
}
#else
void G7Map::map_midpoint_loc(int a, int b)
{
    int w = lw;
    map_wrapped_midpoint(a % w, a / w, b % w, b / w, &a, &b);
    loc_index(a, b);
}
#endif
