#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
extern int event_alarm_memory_bytes;
void __cdecl time_node_dtor_40c5a0()
{
    event_alarm_memory_bytes = event_alarm_memory_bytes - 0x3c;
}
