#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c5.h"
#include "../../include/lom/lp64.h"
void __cdecl op_tcopydoodad(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    float fc;
    int fx, a, b, c, d;
    GameScript *g = vm;
    ScriptValue v = ((W2c2VM *)g)->pop_raise_inline();
    if (script_value_decode(&v, &c, &fx, &fc)) {
        v = ((W2c2VM *)g)->pop_raise_inline();
        if (script_value_decode(&v, &a, (int *)&fc, (float *)&fx)) {
            v = ((W2c2VM *)g)->pop_raise_inline();
            if (script_value_decode(&v, &b, (int *)&fc, (float *)&fx)) {
                v = ((W2c2VM *)g)->pop_raise_inline();
                if (!script_value_decode(&v, &d, (int *)&fc, (float *)&fx)) {
                    g->raise_error(0xe);
                    return;
                }
                v = ((W2c2VM *)g)->pop_raise_inline();
                if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), (int *)&fc, (float *)&fx)) {
                    g->raise_error(0xe);
                    return;
                }
                int *pg = (int *)((B491ec0 *)imp_table)->graphic_get_page(LOM_SLOT(vm));
                if (pg == 0) {
                    g->set_error_message(g_572840);
                    return;
                }
                int *o = (int *)((B492760 *)imp_table)->graphic_get_doodad(d);
                if (o == 0) {
                    g->set_error_message(g_57282c);
                    return;
                }
                if (((W4c5B495a40 *)o)->doodad_is_valid() != 0) {
                    ((W4c5B496340 *)pg)->f496340(o, b, a, c);
                    return;
                }
                g->set_error_message(g_57281c);
                return;
            }
        }
    }
    g->throw_error(0xe);
}
