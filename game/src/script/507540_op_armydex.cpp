#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a4.h"
void __cdecl op_armydex(GameScript *vm)
{
    EngUnit *u;
    if (!fetch_unit(vm, &u))
        return;
    int out;
    ((B527e90 *)((char *)u + (384)))->unit_get_attr_total(3, &out);
    VM_PUSH_LOCALVAL(vm, 1, out);
}
