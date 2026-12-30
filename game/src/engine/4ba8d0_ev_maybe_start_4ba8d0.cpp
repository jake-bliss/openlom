#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#define PI lom_iptr
#else
#define PI int
#endif
void G8Ev::f4ba8d0(PI a)
{
    if (G2C(int, 0) != 0 && (*(unsigned char *)(a + ( 96 )) & 0x20) != 0) {
        int v = *(int *)(a + (144));
        int t = *(int *)((char *)&g_5a7d90 + local_player_record_index * 0x400);
        if (v == t)
            f4ba910(a);
    }
}
