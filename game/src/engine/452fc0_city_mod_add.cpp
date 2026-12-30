extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/city/city_records.h"
struct G2dModSrc : G2dMod {
    int city_mod_add(G2dCity *c);
};
int G2dModSrc::city_mod_add(G2dCity *c)
{
    G2dMod *n = city_mod_pool.f453a60();
    if (n == 0)
        return 0;
    *n = *this;
    n->d[0] = lom_cld(8, &(c->f28));
    n->next = c->f348;
    c->f348 = n;
    return 1;
}
