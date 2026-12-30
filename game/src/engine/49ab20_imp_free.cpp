#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#ifdef __LP64__
#include "../../include/lom/g6imp.h"
struct G6RsN {
    G6ImpEnt e;
    char pc[16];
    int sz;
};
#endif
void G6Sn::imp_free()
{
    if (a0) {
#ifdef __LP64__
        g_583718 -= ((G6RsN *)a0)->sz;
#else
        g_583718 -= a0->sz;
#endif
        a0->f4f5800();
        a0 = 0;
    }
    if (a4) {
        ENG_FREE(a4);
        a4 = 0;
        g_583718 -= a8 * 4;
    }
    lom_cst(8, &(a8),  (0));
    ac = 0;
}
