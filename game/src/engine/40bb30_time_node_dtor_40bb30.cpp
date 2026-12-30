#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
extern int turn_alarm_memory_bytes;
void __cdecl time_node_dtor_40bb30()
{
    turn_alarm_memory_bytes = turn_alarm_memory_bytes - 0x50;
}
