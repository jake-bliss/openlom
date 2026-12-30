#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
void G12LC::polymorph_table_clear()
{
    G12N10 *p = head;
    G12N10 *q;
    if (p != 0) {
        do {
            q = p;
            p = p->next;
            if (q != 0)
                eng_dbg_free(q, eng_dbg_file, 0x3eb, 0);
        } while (p != 0);
    }
    head = 0;
}
