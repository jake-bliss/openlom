#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
void G8Tn::f4bbe50()
{
    player_free_historic_events();
    ((G8Q8 *)((char *)this + (8008)))->f51b820();
    if (G2C(G8Vd *, 80) != 0) {
        G2C(G8Vd *, 80)->v0(1);
        lom_cst(8, &((*(int *)((char *)this + (80)))),  (0));
    }
    fx_set_free();
}
