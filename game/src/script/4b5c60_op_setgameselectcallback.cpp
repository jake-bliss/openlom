#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_setgameselectcallback(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    net_game_select_callback.tag = v.tag;
    LOM_SVW(net_game_select_callback, LOM_SVV(v));
}
