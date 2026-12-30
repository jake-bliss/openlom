#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/battle/combat_time.h"
extern int g_555248[], g_5552b0[], g_555318[], g_555380[];
void __cdecl g1b_45a360(int *, int *, char) __asm__("__Z15dir_rotate_pairPiS_c");
extern Map g_5ae958;
struct __attribute__((aligned(8))) G1BT : Map {
    int combat_cone_cell(int a, int dir, int ring, int *ox, int *oy);
};
int G1BT::combat_cone_cell(int a, int dir, int ring, int *ox, int *oy)
{
    int *px = ox;
    int *py = oy;
    int r;
    *px = -1;
    *py = -1;
    if (ring < 0)
        return -1;
    if (ring > 0x18)
        return -1;
    if (dir == 0 || dir == 2 || dir == 4 || dir == 6) {
        ox = (int *)g_555248[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5591624 + lom_ix(ring) * 4) - 5593504) / 4)];
        oy = (int *)g_5552b0[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5591728 + lom_ix(ring) * 4) - 5593608) / 4)];
        g1b_45a360((int *)&ox, (int *)&oy, (char)dir);
        *px = a % lw;
        *py = a / lw;
        *px = *px - (int)ox;
        r = *py + (int)oy;
    } else {
        *px = a % lw;
        *py = a / lw;
        if (dir == 1) {
            int t1 = g_555318[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5591832 + lom_ix(ring) * 4) - 5593712) / 4)];
            *px = *px + t1;
            int t2 = g_555380[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5591936 + lom_ix(ring) * 4) - 5593816) / 4)];
            r = *py - t2;
        } else {
            if (dir == 3) {
                *px = *px + g_555318[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5591832 + lom_ix(ring) * 4) - 5593712) / 4)];
                *py = *py + g_555380[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5591936 + lom_ix(ring) * 4) - 5593816) / 4)];
            } else if (dir == 5) {
                *px = *px - g_555318[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5591832 + lom_ix(ring) * 4) - 5593712) / 4)];
                *py = *py + g_555380[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5591936 + lom_ix(ring) * 4) - 5593816) / 4)];
            } else if (dir == 7) {
                *px = *px - g_555318[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5591832 + lom_ix(ring) * 4) - 5593712) / 4)];
                *py = *py - g_555380[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5591936 + lom_ix(ring) * 4) - 5593816) / 4)];
            }
            goto L;
        }
    }
    *py = r;
L:
    if (*px >= 0 && *px < lw && *py >= 0 && *py < lh)
        return g_5ae958.loc_index(*px, *py);
    return -1;
}
