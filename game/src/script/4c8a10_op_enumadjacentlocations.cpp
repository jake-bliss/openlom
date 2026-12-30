#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_enumadjacentlocations(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    GameScript *g = vm;
    int x, fx;
    float f;
    ScriptValue p = g->pop_inline();
    ScriptValue b;
    VM_POP_INTO(g, b);
    if (script_value_decode(&b, &x, &fx, &f)) {
        VM_POP_INTO(g, b);
        if (script_value_decode(&b, LOM_SLOT_ADDR(vm), &fx, &f)) {
            int e = g->error_code;
            g->error_code = 0;
            g->error_aux = 0;
            if (e != 0) {
                g->set_error_message(g_55da94);
                return;
            }
            W4b3Region2 *r = (W4b3Region2 *)((W4b3_4c5ec0 *)(g_5aa12c + (31536)))->region_map_get_region((vm_slot));
            r->f4c6fd0(x, p.tag, LOM_SVV(p), g);
            return;
        }
    }
    g->throw_error(0xe);
}
