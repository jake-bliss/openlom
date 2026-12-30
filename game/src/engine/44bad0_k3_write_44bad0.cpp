#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap18.h"

#include "../../include/lom/game/army/pooled_records.h"
int G2dK3::f44bad0(void *fp)
{
    f44b610(fp);
    if (f539660(&ncols, 4, 1, fp) != 1)
        return 0;
    for (int i = 0; i < ncols; i++) {
        int c = 0;
        if (f539660(&cnt[((lom_cm(lom_offmap18_v, lom_offmap18_s, 18, 20 + lom_ix(i) * 4) - 40) / 4)], 4, 1, fp) != 1)
            return 0;
        G2dNode *p;
        for (p = head[i]; p; p = p->next)
            c++;
        if (f539660(&c, 4, 1, fp) != 1)
            return 0;
        for (p = head[i]; p; p = p->next) {
            if (!p->unit_effect_save(fp))
                return 0;
        }
    }
    return 1;
}
