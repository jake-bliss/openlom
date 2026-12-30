#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_g5cd2ec.h"
#include "../../include/lom/types/c_g2rm.h"
int __stdcall unit_group_status5_449060(lom_iptr b)
{
    G2rGrp *g = (G2rGrp *)b;
    int n;
    int out;
    if (g != 0) {
        n = 0;
        b = 0;
        for (int i = 0; i < g->unit_count; i++) {
            G2rM *m = &g->fc4[i];
            int id = m->f0;
            lom_iptr e;
            if (id < 0 || id >= g_5cd2ec.n || g_5cd2ec.d == 0)
                e = 0;
            else
                e = LOM_P2I(g_5cd2ec.d) + ( ( lom_ix ( id * 1000) - 0 ) / 1000 * 1104 + 0 ) ;
            if (e != 0 && *LOM_I2P(int *, e + ( 56 )) == 0) {
                out = 0;
                m->unit_get_attr_total(0x2e, &out);
                if (m->fc >= out)
                    b++;
                n++;
            }
        }
        if (n == 0)
            return 2;
        if (lom_cld(8, &(g->unit_count)) == b)
            return 0;
        if (b > 0)
            return 3;
        if (b == 0 && n > 0)
            return 1;
    }
    return 4;
}
