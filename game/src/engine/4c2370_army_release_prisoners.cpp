#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
void G8Ent::army_release_prisoners()
{
    G8Ent *o = ((G8Gst *)&g_5aa12c)->f482ac0(G2C(int, 2376), 0);
    if (o != 0) {
        o->army_restore_from_prisoner();
        o->f4176d0(0);
    }
    G2C(int, 2376) = -1;
}
