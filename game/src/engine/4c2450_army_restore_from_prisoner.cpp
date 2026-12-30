#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
void G8Ent::army_restore_from_prisoner()
{
    if (G2C(int, 2380) != -1) {
        lom_cst(8, &((*(int *)((char *)this + (144)))),  ((*(int *)((char *)this + (2380)))));
        G2C(int, 2380) = -1;
        if (G2C(int, 2368) != -1) {
            int *o = ((G8Gst *)&g_5aa12c)->f485080(G2C(int, 2368), 0x2f);
            if (o != 0 && o[( 594 )] == G2C(int, 80))
                o[(594)] = -1;
        }
        G2C(int, 2384) = 0;
        G2C(int, 2388) = 0;
        G2C(int, 2392) = 0;
        G2C(char, 2396) = 0;
        G2C(int, 2400) = 0;
        lom_cst(8, &((*(int *)((char *)this + (2368)))),  (-1));
        G2C(int, 2376) = -1;
        lom_cst(8, &((*(unsigned *)((char *)this + (96)))),  ((*(unsigned *)((char *)this + (96))) & 0xdfffffff));
    }
}
