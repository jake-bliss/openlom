#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8Ent::army_is_prisoner()
{
    if (G2C(int, 2368) != -1) {
        int *o = ((G8Gst *)&g_5aa12c)->f485080(G2C(int, 2368), 0x2f);
        if (o != 0)
            return 1;
        lom_cst(8, &((*(int *)((char *)this + (2368)))),  (-1));
    }
    return 0;
}
