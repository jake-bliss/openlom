#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#include "../../include/lom/types/c_g5cd2ec.h"
#include "../../include/lom/types/c_g2rm.h"
int __stdcall unit_group_status2_449790(lom_iptr param)
{
    char *g = (char *)param;
    if (g != 0) {
        int k = 0;
        for (int i = 0; i < LOM_UCOUNT(g); i++) {
            G2rM *m = (G2rM *)lom_urow(g, i);
            int id = m->f0;
            lom_iptr e;
            if (id < 0 || id >= g_5cd2ec.n || g_5cd2ec.d == 0)
                e = 0;
            else
                e = LOM_P2I(g_5cd2ec.d) + ( ( lom_ix ( id * 1000) - 0 ) / 1000 * 1104 + 0 ) ;
            if (e != 0) {
                int out = 0;
                m->unit_get_attr_total(0x2e, &out);
                if (m->fc >= out)
                    k++;
            }
        }
        if (k == LOM_UCOUNT(g))
            return 0;
        if (k == 0)
            return 2;
        if (k > 0)
            return 3;
    }
    return 1;
}
#else
int __stdcall unit_group_status2_449790(int param)
{
    int g = param;
    if (param != 0) {
        int k = 0;
        int i = 0;
        if (0 < *(int *)(param + 0x4c)) {
            G2rM *m = (G2rM *)(param + 0xc4);
            do {
                int id = m->f0;
                lom_iptr e;
                if (id < 0 || id >= g_5cd2ec.n || g_5cd2ec.d == 0)
                    e = 0;
                else
                    e = LOM_P2I(g_5cd2ec.d) + id * 1000;
                if (e != 0) {
                    m->unit_get_attr_total(0x2e, &param);
                    if (m->fc >= param)
                        k++;
                }
                i++;
                m++;
            } while (i < *(int *)(g + 0x4c));
        }
        if (k == *(int *)(g + 0x4c))
            return 0;
        if (k == 0)
            return 2;
        if (k > 0)
            return 3;
    }
    return 1;
}
#endif
