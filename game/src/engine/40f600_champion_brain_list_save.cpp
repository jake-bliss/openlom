#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/lp64.h"
int G1CListC::champion_brain_list_save(int *fp)
{
    int count = 0;
    G1CNodeC *m = head;
    while (m != 0) {
        m = LOM_I2P(G1CNodeC *, m->f4c);
        count++;
    }
    if (eng_fwrite(&count, 4, 1, fp) != 1)
        return 0;
    G1CNodeC *n = head;
    while (n != 0) {
        if (n->champion_brain_write(fp) == 0)
            return 0;
        n = LOM_I2P(G1CNodeC *, n->f4c);
    }
    return 1;
}
