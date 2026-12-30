#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/net/turn_sync.h"
extern char g_5d1ecc[];
int __cdecl f4b6b30(int v) __asm__("__Z9g7_4b6b30i");
struct N9Pr { int a, b; }; struct N9Tb { int v[22]; }; int G8Cn::f4b9210(int *p)
{
    int r = 0;
    if (((N9Pr *)p)->b < 0 || ((N9Tb *)&g_5d1ecc)->v[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6102732 + lom_ix(f4b6b30(((N9Pr *)p)->b)) * 4) - 6162708) / 4)] == 0)
        r = ((G8Gs *)this)->net_post_assign_leader_packet(((N9Pr *)p)->a, ((N9Pr *)p)->b);
    return r;
}
