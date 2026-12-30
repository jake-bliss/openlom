#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
unsigned G8Cn::f4b9870()
{
    unsigned m = 0;
    int i = 1;
    for (;;) {
        G8N *n = G2C(G8N *, 19248);
        int c;
        if (n == 0 || (c = *(int *)((char *)n + (272))) < 1)
            c = 1;
        if (i > c)
            break;
        int h;
        if (n != 0)
            h = n->net_local_computer_id();
        else
            h = 1;
        if (i != h) {
            int *e;
            if (G2C(G8N *, 19248) != 0)
                e = G2C(G8N *, 19248)->net_computer_slot_by_id(i);
            else
                e = 0;
            if (e != 0 && e[1] != 0)
                m |= 1 << i;
        }
        i++;
    }
    return m;
}
