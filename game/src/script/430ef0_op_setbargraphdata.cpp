#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b1.h"
void __cdecl op_setbargraphdata(GameScript *vm)
{
    ScriptValue v = w4b1_pop(vm);
    int a, b, x, fx;
    float f;
    if (!w4b1_conv(v, &a))
        goto bad;
    W4B1_POPM(vm, v);
    if (!script_value_decode(&v, &x, &fx, &f)) {
        w4b1_raise(vm, 0xe);
        return;
    }
    v = w4b1_pop(vm);
    if (!w4b1_conv(v, &b))
        goto bad;
    {
        int *r = ((B4927c0 *)imp_table)->graphic_get_bargraph(b);
        if (r == 0) {
            vm->set_error_message(g_555fc8);
            return;
        }
        ((W4b1_430a40 *)r)->f430a40(x, a);
    }
    return;
bad:
    vm->raise_error(0xe);
}
