#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b3.h"
void __cdecl op_setregionname(GameScript *vm)
{
    char *s;
    int id;
    {
        ScriptValue v = vm->pop_inline();
        int e = vm->error_code;
        vm->error_code = 0;
        vm->error_aux = 0;
        if (e != 0) {
            s = 0;
        } else if ((char)v.tag != 8) {
            vm->throw_error(0xe);
            s = 0;
        } else {
            s = v.s;
        }
    }
    {
        ScriptValue b = vm->pop_inline();
        if (!vmc_dec_int_v(b, &id)) {
            vm->throw_error(0xe);
            return;
        }
    }
    if (s != 0) {
        W4b3Region *r = ((W4b3_4c5ec0 *)(g_5aa12c + (31536)))->region_map_get_region(id);
        r->map_region_set_name(s);
    }
}
