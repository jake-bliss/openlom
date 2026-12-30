#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12UM::polymorph_table_remove(int id)
{
    G12UM *t = this;
    G12N10 *p = head;
    if (p == 0)
        return 0;
    do {
        if (p->a == id) {
            t->head = p->next;
            if (p != 0)
                eng_dbg_free(p, eng_dbg_file, 0x3eb, 0);
            return 1;
        }
        t = (G12UM *)&p->next;
        p = p->next;
    } while (p != 0);
    return 0;
}
