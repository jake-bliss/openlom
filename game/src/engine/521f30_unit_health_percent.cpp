#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap19.h"

#include "../../include/lom/game/core/pools.h"
int G12Sl::unit_health_percent()
{
    G12UD *d = f521e00();
    if (d == 0)
        return 0;
    int k;
    unit_get_attr_total(0x2f, &k);
    G12Un *u = unit_get_figure_group();
    int r;
    if (u == 0) {
        r = *(int *)((char *)d + (312));
        int w = f04;
        if (r >= 1)
            return (w * 100) / k;
        r = w;
    } else {
        int n = u->count;
        int sum = 0;
        if (n > 0) {
            int i = 0;
            do {
                sum += u->amt[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(i++) * 4) - 40) / 4)];
                n--;
            } while (n != 0);
        }
        f04 = sum;
        r = (sum * 100) / (d->f120 * k);
    }
    return r;
}
