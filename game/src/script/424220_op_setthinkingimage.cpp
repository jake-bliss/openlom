#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
#include "../../include/lom/lp64.h"
void __cdecl op_setthinkingimage(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int a, c, fx;
    float ff;
    GameScript *g = vm;
    ScriptValue v = g->pop_inline();
    if (!vmc_dec_int_v(v, &c))
        goto err;
    ScriptValue w = g->pop_inline();
    if (!script_value_decode(&w, LOM_SLOT_ADDR(vm), &fx, &ff)) {
        g->throw_error(0xe);
        return;
    }
    v = g->pop_inline();
    if (!vmc_dec_int_v(v, &a)) {
err:
        g->raise_error(0xe);
        return;
    }
    *(lom_iptr *)&g_5787d8 = ((B492760 *)imp_table)->graphic_get_doodad(a);
    g_5787e0 = LOM_SLOT(vm);
    g_5787e4 = c;
}
