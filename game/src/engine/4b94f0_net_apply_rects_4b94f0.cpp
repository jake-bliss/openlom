#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern char g_5cd358[];
int __stdcall net_apply_rects_4b94f0(int *p)
{
    int i = 0;
    int *q = p;
    do {
        if ((p[0x10] & (1 << i)) != 0)
            ((G8Cn *)&g_5cd358)->net_set_computer_guid(i + 1, *(G8Q4 *)q);
        i++;
        q += 4;
    } while (i < 4);
    return 1;
}
