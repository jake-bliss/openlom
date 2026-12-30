#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p4_b.h"
void __cdecl op_unittype(GameScript *vm)
{
    W4a4Unt u;
    int r = ((W4a4B5241e0 *)g_5cd2ec)->unit_type_table_add(&u);
    VM_PUSH_LOCALVAL(vm, 1, r);
    if (r < 0)
        vm->set_error_message(g_57417c);
}
