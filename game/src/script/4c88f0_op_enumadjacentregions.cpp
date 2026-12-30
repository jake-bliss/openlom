#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_enumadjacentregions(GameScript *vm)
{
    int id;
    ScriptValue p = vm->pop_inline();
    ScriptValue a = vm->pop_inline();
    if (!vmc_dec_int_v(a, &id)) {
        vm->throw_error(0xe);
        return;
    }
    int e = vm->error_code;
    vm->error_code = 0;
    vm->error_aux = 0;
    if (e != 0) {
        vm->set_error_message(g_55da74);
        return;
    }
    W4b3Region2 *r = (W4b3Region2 *)((W4b3_4c5ec0 *)(g_5aa12c + (31536)))->region_map_get_region(id);
    r->map_region_enum_adjacent_regions(p.tag, LOM_SVV(p), vm);
}
