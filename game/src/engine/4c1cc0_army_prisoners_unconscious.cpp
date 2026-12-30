#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8Ent::army_prisoners_unconscious()
{
    if (G2C(int, 2376) != -1) {
        G8Ent *o = ((G8Gst *)&g_5aa12c)->f482ac0(G2C(int, 2376), 0);
        if (o != 0 && 0 < *(int *)((char *)o + (2384)))
            return 1;
    }
    return 0;
}
