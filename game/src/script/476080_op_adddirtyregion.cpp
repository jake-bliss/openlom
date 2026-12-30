#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
void __cdecl op_adddirtyregion(GameScript *vm)
{
    float scr;
    struct Fr {
        int f1;
        ScriptValue v;
        int d; int  c; int  b; int  a;
    } f;
    GameScript *g = vm;
    f.v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&f.v, &f.a, &f.f1, &scr))
        goto err;
    f.v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&f.v, &f.b, &f.f1, &scr))
        goto err;
    f.v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&f.v, &f.c, &f.f1, &scr))
        goto err;
    if (!g->pop_int(&f.d))
        return;
    R4p4 r;
    r.a = f.d;
    r.b = f.c;
    r.c = f.b;
    r.d = f.a;
    ((B476010 *)g_5a79f0)->dirty_region_add_rect(r);
    return;
err:
    g->throw_error(0xe);
}
