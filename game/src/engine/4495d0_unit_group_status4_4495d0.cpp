#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_g5cd2ec.h"
#include "../../include/lom/types/c_g2rm.h"
int __stdcall unit_group_status4_4495d0(lom_iptr a)
{
    G2rGrp *g = (G2rGrp *)a;
    int n4 = 0;
    int b = 0;
    int out;
    a = 0;
    if (g != 0) {
        G2rM *m = g->fc4;
        for (int i = 0; i < g->unit_count; ) {
            int id = m->f0;
            lom_iptr e;
            if (id < 0 || id >= g_5cd2ec.n || g_5cd2ec.d == 0)
                e = 0;
            else
                e = LOM_P2I(g_5cd2ec.d) + ( ( lom_ix ( id * 1000) - 0 ) / 1000 * 1104 + 0 ) ;
            if (e != 0 && *LOM_I2P(int *, e + ( 56 )) == 4) {
                n4++;
                if (m->unit_get_special_effect(4) == 0)
                    a++;
            }
            m->unit_get_attr_total(0x2e, &out);
            if (m->fc >= out)
                b++;
            i++;
            m++;
        }
        if (n4 != 0) {
            if (a == 0)
                return 4;
            if (b == 0)
                return 3;
            if (a == lom_cld(8, &(g->unit_count)))
                return 0;
            if (a > 0)
                return 1;
        }
    }
    return 2;
}
