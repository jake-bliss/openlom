#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_g5cd2ec.h"
#include "../../include/lom/types/c_g2rm.h"
int __stdcall unit_group_status3_4496d0(lom_iptr tot)
{
    G2rGrp *g = (G2rGrp *)tot;
    int k = 0;
    tot = 0;
    if (g != 0) {
        G2rM *m = g->fc4;
        for (int i = 0; i < g->unit_count; ) {
            int id = m->f0;
            lom_iptr e;
            if (id < 0 || id >= g_5cd2ec.n || g_5cd2ec.d == 0)
                e = 0;
            else
                e = LOM_P2I(g_5cd2ec.d) + ( ( lom_ix ( id * 1000) - 0 ) / 1000 * 1104 + 0 ) ;
            if (e != 0 && *LOM_I2P(int *, e + ( 56 )) == 5) {
                tot++;
                if (m->unit_get_special_effect(5) == 0)
                    k++;
            }
            i++;
            m++;
        }
        if (k == g->unit_count)
            return 0;
        if (tot == 0)
            return 1;
        if (tot > 0) {
            if (k == 0)
                return 3;
        }
        if (k > 0)
            return 2;
    }
    return 1;
}
