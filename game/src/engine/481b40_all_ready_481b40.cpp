#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
struct G5Chk5 { int f48a400() __asm__("__ZN6G5GsAW13net_game_roleEv"); };
struct G5Gs82 { unsigned all_ready_481b40(); };
unsigned G5Gs82::all_ready_481b40()
{
    unsigned r = 0;
    int m = ((G5Chk5 *)&g_res)->f48a400();
    switch (m) {
    case 2:
        {
        int a = *(int *)((char *)this + (2712));
        char *pa;
        if (a < 0 || a >= 0x10)
            pa = 0;
        else
            pa = (char *)this + (32256) + ((lom_ix(a * 0x1d84) - 0) / 7556 * 8384 + 0);
        int b = *(int *)((char *)this + (5128));
        char *pb;
        if (b < 0 || b >= 0x10)
            pb = 0;
        else
            pb = (char *)this + (32256) + ((lom_ix(b * 0x1d84) - 0) / 7556 * 8384 + 0);
        if (pa != 0 && pb != 0 && (*(unsigned char *)(pa + (5920)) & 2) != 0 && (*(unsigned char *)(pb + (5920)) & 2) != 0)
        {
            r = 1;
            return r;
        }
        }
        break;
    case 1:
        {
        r = 1;
        int i = 0;
        char *p = (char *)this + (32256);
        do {
            char *q = p;
            if (i < 0 || 0xf < i)
                q = 0;
            if (q != 0 && (*(unsigned char *)(q + (5920)) & 2) == 0)
                r = 0;
            i++;
            p += LOM_PLSTRIDE;
        } while (i < 0x10);
        }
        break;
    }
    return r;
}
