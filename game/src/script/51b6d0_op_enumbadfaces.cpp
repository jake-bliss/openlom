#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a4.h"
void __cdecl op_enumbadfaces(GameScript *vm)
{
    ScriptValue v;
    VM_POP_INTO(vm, v);
    if (v.tag & 0xff)
        ((B51b5d0 *)g_5876d0)->map_view_enum_bad_faces(vm, v);
}
