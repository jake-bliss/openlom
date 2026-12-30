#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_cancelendofcombattickalarms(GameScript *vm)
{
    ((W2Ev *)g_5aee78)->tick_alarm_list_run(vm, g_5af134, 1);
}
