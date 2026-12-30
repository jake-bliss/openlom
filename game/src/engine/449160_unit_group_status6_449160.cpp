#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_g5cd2ec.h"
#include "../../include/lom/types/c_g2rm.h"
int __stdcall unit_group_status6_449160(G2rGrp *g)
{
    int c;
    int a;
    int out;
    if (g != 0) {
        if (!g->army_has_prisoners())
            return 1;
        a = 0;
        c = 0;
        G2rM *m = g->fc4;
        for (int i = 0; i < g->unit_count; ) {
            int id = m->f0;
            lom_iptr e;
            if (id < 0 || id >= g_5cd2ec.n || g_5cd2ec.d == 0)
                e = 0;
            else
                e = LOM_P2I(g_5cd2ec.d) + ( ( lom_ix ( id * 1000) - 0 ) / 1000 * 1104 + 0 ) ;
            if (e != 0) {
                m->unit_get_attr_total(0x2e, &out);
                if (out <= m->fc)
                    a++;
                if (*LOM_I2P(int *, e + ( 56 )) == 1) {
                    if (m->f529180())
                        c++;
                }
            }
            i++;
            m++;
        }
        if (c != 0) {
            if (a < g->unit_count)
                return 3;
            if (c > 0)
                return 0;
        }
    }
    return 2;
}
