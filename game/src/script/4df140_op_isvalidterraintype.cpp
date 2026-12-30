#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_isvalidterraintype(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int x;
    if (!vmc_dec_int(&v, &x)) {
        vm->raise_error(0xe);
        return;
    }
    int r;
    if (x >= 0 && x < g_5aea44 && g_5aea50 != 0) {
        if (*(int *)terrain_types == 0)
            ((B5091c0 *)terrain_types)->f5091c0();
        r = g_5aea50[x] >= 1;
    } else
        r = 0;
    VM_PUSH_LOCALVAL(vm, 1, r ? -1 : 0);
}
