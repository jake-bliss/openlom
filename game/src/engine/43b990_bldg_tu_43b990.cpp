#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders_classes.h"
extern int g_579080;
struct Glob43c310 {
    int fn(int a, int b, int c, int d) __asm__("__ZN9Rec58bArr23building_info_list_findEiiii");
};
extern Glob43c310 g_5cd310;
BldgC::BldgC(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
{
    g_579080 += 0x94;
    init();
    s54 = (short)a2;
    s56 = (short)a3;
    lom_cst(8, &(f58),  (a4));
    lom_cst(8, &(f5c),  (a5));
    f90 = g_5cd310.fn(s54, s56, f58, f5c);
    lom_cst(8, &(f4c),  (a1));
    lom_cst(8, &(f78),  (a6));
    lom_cst(8, &(f64),  (0));
    lom_cst(8, &(f7c),  (a7));
    lom_cst(8, &(f80),  (a8));
}
