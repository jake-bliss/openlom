#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
struct __attribute__((aligned(8))) G1BT {
    int f0; char lom_gap_0[4]; int  f4; char lom_gap_1[4]; int  f8; int  fc; int  f10;
    G1BT *tick_alarm_list_init();
};
G1BT *G1BT::tick_alarm_list_init()
{
    lom_cst(8, &(f0),  (0));
    lom_cst(8, &(f4),  (0));
    f8 = 0;
    fc = 0;
    lom_cst(8, &(f10),  (0));
    return this;
}
