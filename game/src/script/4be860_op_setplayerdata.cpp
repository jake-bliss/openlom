#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
#include "../../include/lom/lp64.h"
void __cdecl op_setplayerdata(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int a, e; lom_iptr o;
    float f10, f14;
    GameScript *g = vm;
    {
        ScriptValue v1 = g->pop_inline();
        switch (v1.tag & 0xff) {
        case 1: a = v1.i << 8; break;
        case 2: a = v1.i; break;
        case 4: a = (int)(v1.f * 256.0); break;
        default: goto bad;
        }
    }
    {
        ScriptValue v2 = g->pop_inline();
        if (!script_value_decode(&v2, LOM_SLOT_ADDR(vm), (int *)&f10, &f14)) {
            g->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue v3 = g->pop_inline();
        switch (v3.tag & 0xff) {
        case 1: e = v3.i; break;
        case 2: e = v3.i >> 8; break;
        case 4: e = (int)v3.f; break;
        default:
bad:
            g->raise_error(0xe);
            return;
        }
    }
    if (f4bdce0(g, (int *)&o) && !((B4bde00 *)o)->player_resource_set(LOM_SLOT(vm), e, a))
        g->set_error_message(msg_invalid_parameters);
}
