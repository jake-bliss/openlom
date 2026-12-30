#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#include "../../include/lom/g6imp.h"
#define G10INFO(e) ((lom_iptr)((G6ImpEnt *)(e))->raw)
#else
#define G10INFO(e) (*(lom_iptr *)((char *)(e) + 8))
#endif
unsigned G10Ob::imp_sprite_direction_frame()
{
    if (G2C(char *, 64) == 0)
        return 0;
    if (G10INFO(G2C(char *, 64)) == 0)
        return 0;
    G10R r;
    void *rec = G2C(void *, 80);
    f4f3b50(&r, rec, ((G10Sub *)((char *)this + (8)))->v0());
    int rb = r.b;
    unsigned ra = r.a;
    if (rb != 0)
        G2C(unsigned, 60) |= 1;
    else
        G2C(unsigned, 60) &= ~1u;
    return ra;
}
