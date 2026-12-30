#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
void G8Tn::f4bb770()
{
    G8Ob *o = ((G8Im *)&imp_table)->graphic_get_imp(G2C(int, 5896));
    if (o != 0) {
        o->imp_free();
        ((G8Ra *)&g_res)->f4f6670(o);
    }
    G2C(int, 5900) = -1;
}
