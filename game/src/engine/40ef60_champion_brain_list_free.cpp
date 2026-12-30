#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/lp64.h"
void G1CListC::champion_brain_list_free()
{
    G1CNodeC *n = head;
    while (n != 0) {
        G1CNodeC *cur = n;
        n = LOM_I2P(G1CNodeC *, cur->f4c);
        if (cur != 0) {
            lom_destroy(cur);
            G1CNodeC::operator delete(cur);
        }
    }
    n = pool;
    while (n != 0) {
        G1CNodeC *cur = n;
        n = LOM_I2P(G1CNodeC *, cur->f4c);
        if (cur != 0) {
            lom_destroy(cur);
            G1CNodeC::operator delete(cur);
        }
    }
}
