#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_thiefnotificationeproc(GameScript *vm)
{
    thief_notification_proc = vm->pop_inline();
}
