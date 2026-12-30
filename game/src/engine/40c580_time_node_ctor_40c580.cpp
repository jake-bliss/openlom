#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
extern int event_alarm_memory_bytes;
struct __attribute__((aligned(8))) G1BT {
    char p00[0x38];
    char lom_gap_0[56]; int f38;
    G1BT *time_node_ctor_40c580();
};
G1BT *G1BT::time_node_ctor_40c580()
{
    event_alarm_memory_bytes = event_alarm_memory_bytes + 0x3c;
    lom_cst(8, &(f38),  (0));
    return this;
}
