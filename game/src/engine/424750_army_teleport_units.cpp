#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
int G1CArmyC::army_teleport_units(unsigned m, int a)
{
    int id2 = a;
    if (id2 == location)
        return -1;
    int n = this->unit_count;
    int cnt = 0;
    int i = 0;
    if (0 < n) {
        do {
            if ((m & (1 << i)) != 0)
                cnt++;
            i++;
        } while (i < n);
    }
    G1CArmyC *t = this;
    if (cnt < n) {
        if (f414e50(~m, &a) == 0)
            return -1;
        t = (G1CArmyC *)g_state.lookup_army(a, 0x2f);
        if (t == 0)
            return -1;
    }
    int w = PF(t, int, 440);
    t->army_teleport(id2);
    Entity *e = ((G1CGS &)g_state).f44c0c0(w, (int *)&m);
    if (e == 0)
        return -1;
    return e->id;
}
