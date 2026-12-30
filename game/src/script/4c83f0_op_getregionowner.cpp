#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p3.h"
void __cdecl op_getregionowner(GameScript *vm)
{
    int id;
    ScriptValue v = vm->pop_inline();
    if (!vmc_dec_int(&v, &id)) {
        vm->raise_error(0xe);
        return;
    }
    char *o = ((W4a3B4c5ec0 *)&region_map)->region_map_get_region(id);
    if (o == 0) {
        vm->set_error_message(g_55da60);
        VM_PUSH_LOCALVAL(vm, 1, -1);
    } else {
        int r = ((W4a3B4c8660 *)o)->f4c8660();
        VM_PUSH_LOCALVAL(vm, 1, r);
    }
}
