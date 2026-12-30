#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/map/terrain.h"
#ifdef __LP64__
extern "C" void lom_log(int, const char *, ...);
extern int g_5cd2f0;
#endif
int G9Pg::army_layout_selection_groups()
{
    memset(g_584610, 0xff, 0x80);
    int n = 0;
    int i = 0;
    if (0 < cnt) {
        G9En *e = el;
        do {
            if (e->f4e7150() != -1) {
                if (n == 0) {
                    g_584610[0] = i;
                    n = 1;
                } else {
                    n = ((n <= 5) - 1 & 5) + 5;
                    goto store;
                }
            } else {
                if (e->f415470() != 0) {
                    if (n > 9)
                        n = 14;
                    else
                        n = ((4 < n) - 1 & 0xfffffffb) + 9;
                    goto store;
                }
                if (n == 4 || n == 9 || n == 14)
                    n++;
                if (n == 0 || n == 5 || n == 10)
                    n++;
                if (n < 15) {
                store:
                    g_584610[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5785104 + lom_ix(n) * 4) - 5817656) / 4)] = i;
                    n++;
                }
            }
            i++;
            e++;
        } while (i < cnt);
    }
    if (10 < n)
        return 2;
    return 5 < n;
}
