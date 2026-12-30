#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
extern int turn_alarm_memory_bytes;
struct __attribute__((aligned(8))) G1BT {
    char p00[0x48];
    char lom_gap_0[16]; int f48;
    G1BT *time_node_ctor_40bb10();
};
G1BT *G1BT::time_node_ctor_40bb10()
{
    turn_alarm_memory_bytes = turn_alarm_memory_bytes + 0x50;
    lom_cst(8, &(f48),  (0));
    return this;
}
