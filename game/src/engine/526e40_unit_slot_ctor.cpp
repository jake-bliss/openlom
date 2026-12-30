#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
extern "C" void *memset(void *, int, unsigned);
G12St *G12St::unit_slot_ctor()
{
    lom_cst(8, &(f0),  (-1));
    f4 = 0;
    f8 = 1;
    fc = 0;
    f10 = 0;
    lom_cst(8, &(f20),  (-1));
    f48 = -1;
    f18 = 0;
    f1c = 0;
    f14 = 0;
    lom_cst(8, &(f24),  (0x200008));
    memset(z, 0, (31));
#ifdef __LP64__
    z[31] = 0;
#endif
    return this;
}
