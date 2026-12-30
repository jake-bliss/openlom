#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Lo::ui_slider_bar_hit_divider(int x, int y)
{
    if ((flags & 1) != 0) {
        int base = iac;
        if (x >= base && x <= *(int *)((char *)o30 + (16)) + base - 1) {
            int k = 0;
            if (0 < n) {
                int *q = &e[1];
                G6Pl4 *o = o30;
                while (y < *q || y > *(int *)((char *)o + (20)) + *q) {
                    k++;
                    q++;
                    if (k >= n)
                        return -1;
                }
                return k;
            }
        }
    } else {
        int base = iac;
        if (y >= base && y <= *(int *)((char *)o30 + (20)) + base - 1) {
            int k = 0;
            if (0 < n) {
                int *q = &e[1];
                G6Pl4 *o = o30;
                do {
                    if (x >= *q && x <= *(int *)((char *)o + (16)) + *q)
                        return k;
                    k++;
                    q++;
                } while (k < n);
            }
        }
    }
    return -1;
}
