#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
#include "../../include/lom/lp64.h"
void G1DImp::f42d570(G1DImpObj **pp, int id)
{
    void *r = (void *)imp_table.graphic_get_imp(id);
    G1DImpObj **q = pp;
    if (r == 0) {
        if (*q != 0) {
            lom_delete(*q);
            *q = 0;
            return;
        }
    } else {
        if (*q == 0)
            *q = new G1DImpObj;
        (*q)->imp_player_set_imp(LOM_P2I(r));
    }
}
