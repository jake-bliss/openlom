#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
G1CRec80::G1CRec80()
{
    art_type_memory_bytes += 0x80;
    f0 = -1;
    lom_cst(8, &(f4),  (0));
    f8 = -1;
    fc = 0;
    f10 = 0;
    f14 = -1;
    f18 = 0;
    G1CVal t;
    t.tag = 0;
    vals[0] = t;
    vals[1] = t;
    vals[2] = t;
    vals[3] = t;
    vals[4] = t;
    vals[5] = t;
    vals[6] = t;
    vals[7] = t;
    vals[8] = t;
    vals[9] = t;
    vals[10] = t;
    f7c = -1;
}
