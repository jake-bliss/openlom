#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_enumquests(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    ((B4c4060 *)&quest_log)->quest_list_enum(v.tag, LOM_SVV(v), vm);
}
