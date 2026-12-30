#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/lp64.h"
extern int g_555728;
extern int g_578138;
int G1CListC::champion_brain_list_remove(int id)
{
    if (mode != 0) {
        if (id == g_555728) {
            g_578138 = 1;
            return 1;
        }
        return 0;
    }
    G1CNodeC *prev = 0;
    G1CNodeC *cur = head;
    while (cur != 0) {
        if (cur->f04 == id) {
            if (prev == 0) {
                head = LOM_I2P(G1CNodeC *, cur->f4c);
                champion_brain_recycle(cur);
                return 1;
            }
            prev->f4c = cur->f4c;
            champion_brain_recycle(cur);
            return 1;
        }
        prev = cur;
        cur = LOM_I2P(G1CNodeC *, cur->f4c);
    }
    return 0;
}
