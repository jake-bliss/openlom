#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/interface/selection.h"
int G2BSel::f437760()
{
    unsigned t1, t2;
    G2BSelEnt *o = map_entity_table.f4f6000(owner);
    if (!o)
        return 0;
    loc = lom_cld(8, &(o->f1c));
    G2BSelEnt *e = map_entity_table.f4fbed0(0);
    int n = 0;
    for (; e; e = map_entity_table.f4fbed0(e)) {
        if (f4373e0(e, &t1))
            n++;
    }
    if (n == 0)
        return 0;
    nrecs = 0;
    if (cap < n) {
        if (recs)
            eng_dbg_free(recs, eng_dbg_file, 0x3f6, 0);
        recs = (int *)eng_dbg_alloc(n << 4, eng_dbg_file, 0x3fa, 0);
        if (!recs) {
            cap = 0;
            return 0;
        }
        cap = n;
    }
    G2BSelEnt *e2 = map_entity_table.f4fbed0(0);
    for (; e2; e2 = map_entity_table.f4fbed0(e2)) {
        if (f4373e0(e2, &t2)) {
            recs[nrecs * 4] = lom_cld(8, &(e2->id));
            recs[nrecs * 4 + 1] = lom_cld(8, &(e2->f1c));
            recs[nrecs * 4 + 2] = 0x7ffffffe;
            recs[nrecs * 4 + 3] = e2->f421880(t2);
            nrecs++;
        }
    }
    return 1;
}
