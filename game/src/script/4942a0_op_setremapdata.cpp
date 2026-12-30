#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_setremapdata(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int a, d, c;
    float f;
    GameScript *g = vm;
    ScriptValue p = g->pop_inline();
    if (!vmc_dec_int(&p, &a))
        goto bad;
    {
        ScriptValue q = g->pop_inline();
        if (!script_value_decode(&q, LOM_SLOT_ADDR(vm), &c, &f)) {
            g->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue r = g->pop_inline();
        if (!vmc_dec_int(&r, &d))
            goto bad;
    }
    {
        int *o = ((W4c3B4928E0 *)imp_table)->graphic_get_remap(d);
        if (o == 0) {
            g->set_error_message(g_55c5c4);
            return;
        }
        if (((W4c3B491C20 *)imp_table)->graphic_slot_at(LOM_SLOT(vm)) == 0) {
            g->set_error_message(g_55c5b0);
            return;
        }
        if (((W4c3B4B9E00 *)g_5cd34c)->sprite_ref_palette_get(a) == 0) {
            g->set_error_message(g_55c5a4);
            return;
        }
        o[0] = a;
        o[1] = LOM_SLOT(vm);
    }
    return;
bad:
    g->raise_error(0xe);
}
