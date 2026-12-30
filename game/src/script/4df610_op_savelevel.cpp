#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b4.h"
#include "../../include/lom/lp64.h"
void __cdecl op_savelevel(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    GameScript *g = vm;
    ScriptValue v;
    int fx;
    float ff;
    VM_POP_INTO(g, v);
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &fx, &ff)) {
        g->error_code = 0xe;
        goto rep;
    }
    {
        short lvl = (short)LOM_SLOT(vm);
        if (lvl == -1)
            return;
        if (((W4b4LevelSet *)g_5ae958)->map_save_level(lvl)) {
            ((W4b4Game *)g_5aa12c)->f488660(lvl, g_5cd1ec != 0);
            vm_push_tp(g, 1, -1);
            return;
        }
        vm_push_tp(g, 1, 0);
        return;
    }
rep:
    g->report();
    g->error_code = 0;
    g->error_aux = 0;
}
