#include "../../include/lom/unit.h"
#include "../../include/lom/game/city/city_records.h"
struct G2dV5 {
    int v[5];
    void clear()
    {
        for (int i = 0; i < 5; i++)
            v[i] = 0;
    }
    void add(const int *s)
    {
        for (int i = 0; i < 5; i++)
            v[i] = v[i] + s[i];
    }
};
int __cdecl city_mod_sum(G2dCity *c, G2dV5 *out)
{
    if (c == 0)
        return 0;
    G2dMod *m = c->f348;
    out->clear();
    while (m != 0) {
        out->add(&m->d[1]);
        m = m->next;
    }
    return 1;
}
