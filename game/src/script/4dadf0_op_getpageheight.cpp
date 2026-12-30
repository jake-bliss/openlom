#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_getpageheight(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    GameScript *g = vm;
    int fx;
    float f;
    ScriptValue a = vm_pop_raise(g);
    if (!script_value_decode(&a, LOM_SLOT_ADDR(vm), &fx, &f)) {
        g->throw_error(0xe);
        return;
    }
    W4b3Pic *p = (W4b3Pic *)W4B3_PAGES->graphic_get_page(LOM_SLOT(vm));
    if (p == 0) {
        W4b3Pic **q = W4B3_PAGES2->f492de0(LOM_SLOT(vm));
        if (q != 0)
            p = *q;
        if (p == 0) {
            g->set_error_message(g_5726f8);
            VM_PUSH_LOCALVAL(g, 1, 0);
            return;
        }
    }
    VM_PUSH_LOCALVAL(g, 1, p->h);
}
