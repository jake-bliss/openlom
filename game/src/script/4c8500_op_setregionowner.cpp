#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
#include "../../include/lom/lp64.h"
void __cdecl op_setregionowner(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    GameScript *g = vm;
    float ff;
    int fx, x;
    ScriptValue v = g->pop_inline();
    if (!vmc_dec_int(&v, &x)) {
        g->raise_error(0xe);
        return;
    }
    v = g->pop_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &fx, &ff)) {
        g->throw_error(0xe);
        return;
    }
    int *o = ((B4c5ec0 *)&region_map)->region_map_get_region(x);
    if (o == 0) {
        g->set_error_message(g_55da60);
        return;
    }
    o[( 6 )] = LOM_SLOT(vm);
}
