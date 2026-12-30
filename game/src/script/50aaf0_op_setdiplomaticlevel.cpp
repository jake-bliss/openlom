#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
#include "../../include/lom/lp64.h"
void __cdecl op_setdiplomaticlevel(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int x, f1; lom_iptr o;
    float f2;
    GameScript *g = vm;
    {
        ScriptValue v1 = g->pop_inline();
        switch (v1.tag & 0xff) {
        case 1: x = v1.i; break;
        case 2: x = v1.i >> 8; break;
        case 4: x = (int)v1.f; break;
        default:
            g->raise_error(0xe);
            return;
        }
    }
    {
        ScriptValue v2 = g->pop_inline();
        if (!script_value_decode(&v2, LOM_SLOT_ADDR(vm), &f1, &f2)) {
            g->throw_error(0xe);
            return;
        }
    }
    if (!f4bdce0(g, (int *)&o))
        return;
    char *rec = (LOM_SLOT(vm) >= 0 && LOM_SLOT(vm) < 16) ? (char *)&((S136p4 *)(o + ( 3440 )))[LOM_SLOT(vm)] : 0;
    if (rec == 0) {
        g->set_error_message(g_57398c);
        return;
    }
    *(int *)(rec + 0xc) = x;
    int t;
    if (x < 0xb5)
        t = 0x32;
    else if (x < 0xbf)
        t = 0x37;
    else if (x < 0xd3)
        t = 0x3c;
    else
        t = x < 0xdd ? 0x41 : 0x46;
    ((B49f410 *)(rec + 0x18))->player_intel_raise_to_floor(t);
}
