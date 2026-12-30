#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
extern int move_alarm_memory_bytes;
struct __attribute__((aligned(8))) G1BT {
    char p00[0x40];
    char lom_gap_0[64]; int f40;
    G1BT *army_node_ctor_40d2e0();
};
G1BT *G1BT::army_node_ctor_40d2e0()
{
    move_alarm_memory_bytes = move_alarm_memory_bytes + 0x48;
    lom_cst(8, &(f40),  (0));
    return this;
}
