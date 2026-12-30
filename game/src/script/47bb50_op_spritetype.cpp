#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_g.h"
void __cdecl op_spritetype(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int a;
    if (!vmc_dec_int(&v, &a)) {
        vm->raise_error(0xe);
        return;
    }
    int *p = map_entity_table.f4f6000(a);
    if (p == 0) {
        VM_PUSH_LOCALVAL(vm, 1, -1);
    } else {
        VM_PUSH_LOCALVAL(vm, 1, p[( 2 )]);
    }
}
