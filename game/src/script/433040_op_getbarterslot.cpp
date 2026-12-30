#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b1.h"
#include "../../include/lom/lp64.h"
void __cdecl op_getbarterslot(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    struct Fr {
        int b;
        int s0; int  s1; int  s2; int  s3;
        float f;
        int fx;
        ScriptValue v;
    } f;
    GameScript *g = vm;
    W4B1_POPR(g, f.v);
    if (!script_value_decode(&f.v, LOM_SLOT_ADDR(vm), &f.fx, &f.f)) {
        g->error_code = 0xe;
        goto rep;
    }
    W4B1_POPR(g, f.v);
    if (!script_value_decode(&f.v, &f.b, (int *)&f.f, (float *)&f.fx)) {
        g->error_code = 0xe;
        goto rep;
    }
    {
        int a = LOM_SLOT(vm);
        char *r = ((B432a60 *)g_584cd4)->barter_item_for_current_player(f.b, a);
        if (r == 0)
            W4B1_PUSH_RET(g, 0, full);
        ((W4b1_432c70 *)r)->barter_item_get(&f.s3, &f.s2, &f.s1, &f.s0);
        int res = f432ae0(f.s3, f.s2, f.s1, f.s0);
        W4B1_PUSH_RET(g, res, full);
    }
full:
    g->error_code = 3;
rep:
    g->report();
    g->error_code = 0;
    g->error_aux = 0;
}
