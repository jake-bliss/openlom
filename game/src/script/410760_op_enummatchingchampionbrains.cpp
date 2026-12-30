#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a1.h"
#include "../../include/lom/lp64.h"
void __cdecl op_enummatchingchampionbrains(GameScript *vm)
{
    ScriptValue a = vm->pop_inline();
    if ((a.tag & 0xff) != 0) {
        ScriptValue b = vm->pop_inline();
        if ((b.tag & 0xff) != 0)
            ((B40f220 *)g_5aeed0)->champion_brain_list_enum_matching(vm, a.tag, LOM_SVV(a), b.tag, b.i);
    }
}
