#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b1.h"
#include "../../include/lom/lp64.h"
struct W4b1Brain40eb70 {
    void champion_brain_locate_owner(lom_iptr *a, int *b) __asm__("__ZN8G1CNodeC27champion_brain_locate_ownerEPP6EntityPi");
    void champion_brain_run(GameScript *g, lom_iptr a, int b) __asm__("__ZN8G1CNodeC18champion_brain_runEP10GameScriptP6Entityi");
};
void __cdecl op_rerunbrain(GameScript *vm)
{
    GameScript *g = vm;
    ScriptValue v = w4b1_pop(g);
    int id;
    if (!vm_conv_int(v, &id)) {
        w4b1_raise(g, 0xe);
        return;
    }
    char *r = (char *)((B40f4e0 *)g_5aeed0)->champion_brain_list_find(id);
    if (r == 0) {
        g->set_error_message(g_5557b8);
        W4B1_PUSH(g, 1, 0);
        return;
    }
    lom_iptr a = 0;
    int b = -1;
    ((W4b1Brain40eb70 *)r)->champion_brain_locate_owner(&a, &b);
    ((W4b1Brain40eb70 *)r)->champion_brain_run(g, a, b);
}
