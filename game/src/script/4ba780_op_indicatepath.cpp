#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a4.h"
#include "../../include/lom/lp64.h"
void __cdecl op_indicatepath(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int a;
    if (!vmc_dec_int(&v, &a)) {
        vm->throw_error(0xe);
        return;
    }
    char *r = ((B482ac0 *)g_5aa12c)->f482ac0(a, 0);
    if (r == 0) {
        vm->set_error_message(g_55d658);
        return;
    }
    ((B4fbc50 *)map_entity_table)->f4fbc50(LOM_P2I(r));
}
