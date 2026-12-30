#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c1.h"
#include "../../include/lom/lp64.h"
void __cdecl op_setbarterslot(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int fx, o1, o2, o3, o4, a, b;
    float ff;
    GameScript *g = vm;
    ScriptValue v = g->pop_inline();
    unsigned t = v.tag & 0xff;
    a = v.i;
    if (t != 1) {
        if (t == 2) {
            a = v.i >> 8;
        } else {
            if (t != 4)
                goto bad;
            a = (int)v.f;
        }
    }
    v = g->pop_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &fx, &ff)) {
        g->throw_error(0xe);
        return;
    }
    v = g->pop_inline();
    t = v.tag & 0xff;
    b = v.i;
    if (t != 1) {
        if (t == 2) {
            b = v.i >> 8;
        } else {
            if (t != 4) {
bad:
                g->raise_error(0xe);
                return;
            }
            b = (int)v.f;
        }
    }
    char *s = ((W4c1C432a60 *)g_584cd4)->barter_item_for_current_player(b, LOM_SLOT(vm));
    if (s != 0) {
        w4c1f432b30(a, &o1, &o2, &o3, &o4);
        ((W4c1C432d40 *)s)->barter_item_set(o1, o2, o3, o4);
        return;
    }
    g->set_error_message(g_556038);
}
