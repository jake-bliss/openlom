#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c4.h"
#include "../../include/lom/lp64.h"
void __cdecl op_enumplayerknownspells(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int c;
    float f1, f2;
    W2c1VM *g = (W2c1VM *)vm;
    ScriptValue v = g->pop_raise_inline();
    unsigned t = v.tag;
    lom_svpay pl = LOM_SVV(v);
    if (vmc_41da00(g) == 0) {
        if ((t & 0xff) != 6 || (t & 0x100)) {
            g->throw_error(0x12);
            t = 0;
        }
    } else {
        t = 0;
    }
    v = g->pop_raise_inline();
    if (script_value_decode(&v, &c, (int *)&f2, &f1)) {
        v = g->pop_raise_inline();
        if (script_value_decode(&v, LOM_SLOT_ADDR(vm), (int *)&f1, &f2)) {
            EngPlayerRec *p = (LOM_SLOT(vm) >= 0 && LOM_SLOT(vm) < 16) ? &g_players[LOM_SLOT(vm)] : 0;
            if (p == 0) {
                g->set_error_message(msg_getplayerintelinfo_no_me);
                return;
            }
            char *q = (c >= 0 && c < 16) ? (char *)p + (3440) + ((lom_ix(c * 136) - 0) / 136 * 152 + 0) : 0;
            if (q == 0) {
                g->set_error_message(msg_no_you_player);
                return;
            }
            ((W4c4B4bf000 *)(q + (128)))->f4bf000(g, t, pl);
            return;
        }
    }
    g->throw_error(0xe);
}
