#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
void G6Sn::imp_reset()
{
    a0 = 0;
    a11c = 0;
    a4 = 0;
    lom_cst(8, &(a8),  (0));
    ac = 0;
    a120 = 1;
}
#ifdef __LP64__
extern "C" int lom_sn_a120(const void *p) { return ((const G6Sn *)p)->a120; }
#endif
