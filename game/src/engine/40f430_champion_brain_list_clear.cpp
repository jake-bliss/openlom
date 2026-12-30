#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/lp64.h"
void G1CListC::champion_brain_list_clear()
{
    G1CNodeC *n = head;
    while (n != 0) {
        G1CNodeC *cur = n;
        n = LOM_I2P(G1CNodeC *, cur->f4c);
        champion_brain_recycle(cur);
    }
    head = 0;
}
