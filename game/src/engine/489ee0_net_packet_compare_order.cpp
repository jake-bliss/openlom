#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/types/c_g5pkf.h"
struct G5PkC : G5PkF {
    int *f48c2b0() __asm__("__ZN5G5PkF23net_packet_timing_blockEv");
};
struct G5Chk3 { unsigned f48a400() __asm__("__ZN6G5GsAW13net_game_roleEv"); };
int __cdecl net_packet_compare_order(int *a, int *b)
{
    int *pa = ((G5PkC *)a)->f48c2b0();
    int *pb = ((G5PkC *)b)->f48c2b0();
    int kb = *(unsigned char *)((char *)b + 4);
    if ((char)a[1] == '=') {
        if (kb != '=')
            return 1;
    } else if (kb == '=') {
        return -1;
    }
    if (*((char *)a + 7) != *((char *)b + 7)) {
        unsigned u = ((G5Chk3 *)&g_res)->f48a400();
        if (*(unsigned char *)((char *)a + 7) != u) {
            u = ((G5Chk3 *)&g_res)->f48a400();
            return (int)(*(unsigned char *)((char *)b + 7) == u);
        }
        u = ((G5Chk3 *)&g_res)->f48a400();
        return -(int)(*(unsigned char *)((char *)a + 7) == u);
    }
    if (pa == 0) {
        if (pb == 0)
            return *a - *b;
    } else {
        if (pb == 0)
            return 1;
        int x = *pa;
        int y = *pb;
        if (x == y) {
            unsigned r = ((G5PkC *)a)->net_packet_is_ready();
            if (r == 0)
                return -1;
            r = ((G5PkC *)b)->net_packet_is_ready();
            if (r == 0)
                return 1;
            return *a - *b;
        }
        if (x != -2) {
            if (y == -2)
                return 1;
            return x - y;
        }
    }
    return -1;
}
