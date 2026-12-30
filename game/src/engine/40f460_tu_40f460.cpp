#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/lp64.h"
extern int g_578138;
void G1CListC::f40f460(GameScript *vm)
{
    lom_cst(8, &(mode),  (1));
    G1CNodeC *prev = 0;
    G1CNodeC *cur = head;
    while (cur != 0) {
        if (cur->f08 >= 0) {
            cur->champion_brain_run(vm, 0, -1);
            if (g_578138 != 0) {
                G1CNodeC *nx = LOM_I2P(G1CNodeC *, cur->f4c);
                if (prev == 0)
                    head = nx;
                else
                    prev->f4c = LOM_P2I(nx);
                champion_brain_recycle(cur);
                cur = nx;
                continue;
            }
        }
        prev = cur;
        cur = LOM_I2P(G1CNodeC *, cur->f4c);
    }
    lom_cst(8, &(mode),  (0));
}
