#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#include "../../include/lom/lp64.h"
int G12LC::polymorph_table_load(void *fp)
{
    unsigned sz;
    int n;
    int i;
    int tmp[3];
    G12N10 *p;
    polymorph_table_clear();
    if (eng_fread(&n, 4, 1, fp) != 1)
        return 0;
    if (eng_fread(&sz, 4, 1, fp) == 1) {
        if (sz > 0xc)
            return 0;
        if (0 < n) {
            i = 0;
            tmp[0] = 0;
            tmp[1] = 0;
            tmp[2] = 0;
            if (0 < n) {
                while (1) {
                    p = (G12N10 *)eng_dbg_alloc(LOM_SZ(0x10, (int)sizeof(G12N10)), eng_dbg_file, 0x3ef, 0);
                    if (p == 0)
                        return 0;
                    p->next = head;
                    head = p;
                    if (eng_fread(tmp, sz, 1, fp) != 1)
                        break;
                    i++;
                    p->a = tmp[0];
                    p->b = tmp[1];
                    p->c = tmp[2];
                    if (n <= i)
                        return 1;
                }
                return 0;
            }
        }
        return 1;
    }
    return 0;
}
