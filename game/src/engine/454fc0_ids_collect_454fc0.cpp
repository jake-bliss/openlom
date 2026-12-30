#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/core/engine.h"
extern Map g_5ae958;
extern int *g_5ae970;
extern int free_neighbor_tiles[];
int __stdcall ids_collect_454fc0(int first, int count)
{
    free_neighbor_tiles[0] = first;
    if (count <= 1)
        return 1;
    memset(&free_neighbor_tiles[1], 0xff, 0xc4);
    int n = 1;
    int k = 0;
    int *kp = free_neighbor_tiles;
    do {
        int *w = &free_neighbor_tiles[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5739376 + lom_ix(n) * 4) - 5771416) / 4)];
        int j = 0;
        int idx = *kp;
        do {
            int p = g_5ae970[idx * 8 + j];
            unsigned fl;
            g_5ae958.get_flagword(&fl, p);
            if ((fl & 0x200000) && g_5ae958.loc_find_id_of_class(p, 0) == -1) {
                int dup = 1;
                if (kp > free_neighbor_tiles) {
                    int *e = free_neighbor_tiles;
                    for (int m = 0; m < k; m++, e++) {
                        if (*e == p) {
                            dup = 0;
                            break;
                        }
                    }
                }
                if (dup) {
                    n++;
                    *w++ = p;
                }
                if (n >= count)
                    return n;
            }
            j++;
        } while (j < 8);
        k++;
        kp++;
        if (k >= n)
            break;
    } while (n < count);
    return n;
}
