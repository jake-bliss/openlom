#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
#include "../../include/lom/lp64.h"
void __cdecl op_naddspriteunit(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int b, c, d;
    int f1;
    float f2;
    GameScript *g = vm;
    ScriptValue v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &f1, &f2))
        goto err;
    v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &b, &f1, &f2))
        goto err;
    v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &c, &f1, &f2))
        goto err;
    v = g->pop_inline();
    if (!script_value_decode(&v, &d, &f1, &f2)) {
err:
        g->throw_error(0xe);
        return;
    }
    ((B4ed0d0 *)g_5aa12c)->net_send_add_sprite_unit(d, c, b, LOM_SLOT(vm));
}
