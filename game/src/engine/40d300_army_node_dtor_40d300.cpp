#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
extern int move_alarm_memory_bytes;
void __cdecl army_node_dtor_40d300()
{
    move_alarm_memory_bytes = move_alarm_memory_bytes - 0x48;
}
