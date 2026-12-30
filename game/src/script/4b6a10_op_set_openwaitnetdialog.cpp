#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_set_openwaitnetdialog(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    open_wait_net_dialog_proc.tag = v.tag;
    LOM_SVW(open_wait_net_dialog_proc, LOM_SVV(v));
}
