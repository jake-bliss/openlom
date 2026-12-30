#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c5.h"
#include "../../include/lom/lp64.h"
void __cdecl op_copydoodad(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    float fc;
    int fx, a, b, c;
    GameScript *g = vm;
    ScriptValue v = ((W2c2VM *)g)->pop_raise_inline();
    if (script_value_decode(&v, &a, &fx, &fc)) {
        v = ((W2c2VM *)g)->pop_raise_inline();
        if (script_value_decode(&v, &b, (int *)&fc, (float *)&fx)) {
            VM_POP_INTO(g, v);
            if (script_value_decode(&v, &c, (int *)&fc, (float *)&fx)) {
                VM_POP_INTO(g, v);
                if (script_value_decode(&v, LOM_SLOT_ADDR(vm), (int *)&fc, (float *)&fx)) {
                    int *pg = (int *)((B491ec0 *)imp_table)->graphic_get_page(LOM_SLOT(vm));
                    if (pg == 0) {
                        g->set_error_message(g_572840);
                        return;
                    }
                    int *o = (int *)((B492760 *)imp_table)->graphic_get_doodad(c);
                    if (o == 0) {
                        g->set_error_message(g_57282c);
                        return;
                    }
                    if (((W4c5B495a40 *)o)->doodad_is_valid() != 0) {
                        ((W4c5B495db0 *)pg)->f495db0(o, b, a);
                        return;
                    }
                    g->set_error_message(g_57281c);
                    return;
                }
            }
        }
    }
    g->throw_error(0xe);
}
