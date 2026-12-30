#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/game/script/ops_w2d_p2.h"
#include "../../include/lom/lp64.h"
void __cdecl op_getplayerintelinfo(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    struct Fr {
        int b; int  a;
        float fc; float  f10;
        ScriptValue v;
    } f;
    GameScript *g = vm;
    f.v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&f.v, &f.a, (int *)&f.f10, &f.fc)) {
        g->throw_error(0xe);
        return;
    }
    f.v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&f.v, &f.b, (int *)&f.fc, &f.f10)) {
        g->raise_error(0xe);
        return;
    }
    f.v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&f.v, LOM_SLOT_ADDR(vm), (int *)&f.fc, &f.f10)) {
        g->raise_error(0xe);
        return;
    }
    int c = LOM_SLOT(vm);
    EngPlayerRec *p = (c >= 0 && c < 16) ? &g_players[c] : 0;
    if (p == 0) {
        g->set_error_message(msg_getplayerintelinfo_no_me);
        return;
    }
    char *q = (f.b >= 0 && f.b < 16) ? (char *)p + ((lom_ix(f.b * 136) - 0) / 136 * 152 + 0) + (3440) : 0;
    if (q == 0) {
        g->set_error_message(msg_no_you_player);
        return;
    }
    int r = ((B49f300_d2 *)(q + 0x18))->player_intel_get(f.a);
    VM_PUSH_LOCALVAL(g, 1, r);
}
