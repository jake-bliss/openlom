#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b4.h"
#include "../../include/lom/lp64.h"
void __cdecl op_getterrain(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    GameScript *g = vm;
    int fx;
    float ff;
    int x;
    ScriptValue v = vm_pop_raise(g);
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &fx, &ff)) {
        g->error_code = 0xe;
    } else {
        v = vm_pop_raise(g);
        if (!script_value_decode(&v, &x, (int *)&ff, (float *)&fx)) {
            g->error_code = 0xe;
        } else {
            int t = W4B4_MAP->f4a5240(x, LOM_SLOT(vm));
            int r = ((W4b4TerrTab *)terrain_types)->f508f10(t);
            int n = g->sp;
            if (n != 0) {
                n--;
                g->sp = n;
                lom_cst(8, &(g->stack[n].tag),  (1));
                lom_cst(8, &(g->stack[n].i),  (r));
                return;
            }
            g->error_code = 3;
        }
    }
    g->report();
    g->error_code = 0;
    g->error_aux = 0;
}
