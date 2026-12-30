#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b3.h"
void __cdecl op_getregionfaiths(GameScript *vm)
{
    int id;
    ScriptValue a = vm->pop_inline();
    if (!vmc_dec_int_v(a, &id)) {
        vm->raise_error(0xe);
        return;
    }
    W4b3Region *r = ((W4b3_4c5ec0 *)(g_5aa12c + (31536)))->region_map_get_region(id);
    int n = 0;
    for (int i = 0; i < 8; i++) {
        if (r->map_region_has_faith(i)) {
            VM_PUSH_LOCALVAL(vm, 1, i);
            n++;
        }
    }
    VM_PUSH_LOCALVAL(vm, 1, n);
}
