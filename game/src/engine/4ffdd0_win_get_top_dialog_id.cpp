#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
struct G10Fd {
    char p[0x25318];
    char lom_gap_0[1440]; int cur;
    char lom_gap_1[4]; char p2[0x25598 - 0x2531c];
    char lom_gap_2[300]; int n;
    char p3[4];
    char *tab;
    int win_get_top_dialog_id();
};
int G10Fd::win_get_top_dialog_id()
{
    long c = lom_cld(8, &(cur));
    int k = n;
    if (c != 0) {
        int i = 0;
        if (k > 0) {
            char *t = tab;
            do {
                if (c == (long)t)
                    return i + 0x11000000;
                i++;
                t += (224);
            } while (i < k);
        }
    }
    return -1;
}
