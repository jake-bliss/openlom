#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/lp64.h"
extern ScriptValue special_building_proc;
void __cdecl op_specialbuildingcallback(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    special_building_proc.tag = v.tag;
    LOM_SVW(special_building_proc, LOM_SVV(v));
}
