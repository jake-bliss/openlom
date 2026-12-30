#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern "C" __declspec(dllimport) int __stdcall GetCursorPos(void *);
extern int path_indicator_imp;
extern int g_5a9de0;
extern int g_sort_flag;
struct E3Pt {
#ifdef __LP64__
    int x;
    int y;
#else
    long x;
    long y;
#endif
};
struct E3Lst : EntityTable {
    int lst_activate_4fbb10(int a, int b);
};
#define recs ((Cls8 *)aux)
int E3Lst::lst_activate_4fbb10(int a, int b)
{
    table_expire_by_key(b);
    for (int i = 0; i < first_dynamic; i++) {
        if (((unsigned char *)&recs[i])[(96)] & 2) {
            recs[i].set_flag2(1);
            lom_cst(8, &(recs[i].loc1c),  (a));
            recs[i].f4f5a90(path_indicator_imp);
            recs[i].f4f5b30(4);
            recs[i].f44 = 4;
            recs[i].vslot7();
            recs[i].f4f5b70(0);
            recs[i].vslot7();
            recs[i].f4c = b;
            recs[i].f48 = g_5a9de0;
            recs[i].f50 = 1;
            E3Pt pt;
            GetCursorPos(&pt);
            lom_cst(8, &(recs[i].f0c),  (pt.x));
            lom_cst(8, &(recs[i].f10),  (pt.y));
            g_sort_flag = 1;
            build_sorted_b();
            return 1;
        }
    }
    return 0;
}
