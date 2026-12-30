#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b1.h"
void __cdecl op_championbrainnotify(GameScript *vm)
{
    ScriptValue v = w4b1_pop(vm);
    int id;
    if (!vm_conv_int(v, &id)) {
        w4b1_raise(vm, 0xe);
        return;
    }
    W4b1_Notice *r = (W4b1_Notice *)((B40f4e0 *)g_5aeed0)->champion_brain_list_find(id);
    W4b1_Notice n;
    if (r == 0) {
        n.id = id;
        n.type = 2;
        r = &n;
    }
    ((W4b1_40f070 *)g_5aa12c)->f40f070(r);
}
