#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/lp64.h"
G1CNodeC *G1CListC::champion_brain_list_find(int id)
{
    for (G1CNodeC *n = head; n != 0; n = LOM_I2P(G1CNodeC *, n->f4c)) {
        if (n->f04 == id)
            return n;
    }
    return 0;
}
