#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct __attribute__((aligned(8))) Obj4010d0 {
    int kind; char lom_gap_0[4]; int  target; char lom_gap_1[4]; int  dest; char lom_gap_2[4]; int  f0c;
    char lom_gap_3[4]; unsigned char e;
    char p[3];
    char lom_gap_4[4]; int f;
    void army_reset_order_to_idle(Entity *x);
};
void Obj4010d0::army_reset_order_to_idle(Entity *x)
{
    lom_cst(8, &(kind),  (1));
    lom_cst(8, &(dest),  (lom_cld(8, &(x->location))));
    lom_cst(8, &(target),  (-1));
    lom_cst(8, &(f0c),  (-1));
    e &= 0xfc;
    lom_cst(8, &(f),  (0));
}
