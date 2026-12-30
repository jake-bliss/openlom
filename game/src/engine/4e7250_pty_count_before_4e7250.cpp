#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/map/terrain.h"
int __stdcall f4e7250(int key)
{
    int idx = 0;
    int r = 0;
    int k;
    for (k = 0; k < 32; k++) {
        if (g_584690[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5785232 + lom_ix(k) * 4) - 5817784) / 4)] == key) {
            idx = k;
            break;
        }
    }
    int lo = idx - 4;
    if (lo < 0 || 14 < idx) {
        r = -1;
    } else if (lo < idx) {
        int *p = g_584690 + ((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5785232 + lom_ix(lo) * 4) - 5817784) / 4);
        int n = idx - lo;
        do {
            if (*p != -1)
                r++;
            p++;
            n--;
        } while (n != 0);
        return r;
    }
    return r;
}
