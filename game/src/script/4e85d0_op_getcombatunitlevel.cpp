#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b4.h"
#include "../../include/lom/lp64.h"
void __cdecl op_getcombatunitlevel(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    GameScript *g = vm;
    int side;
    int fx;
    float ff;
    ScriptValue v = vm_pop_raise(g);
    if (!script_value_decode(&v, &side, &fx, &ff)) {
        g->error_code = 0xe;
    } else {
        v = vm_pop_raise(g);
        if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &fx, &ff)) {
            g->error_code = 0xe;
        } else {
            int best = 0;
            int last = (*(int *)(map_entity_table + (48)));
            for (int i = (*(int *)(map_entity_table + (72))); i <= last; i++) {
                W4b4CEnt *e = W4B4_CTAB->f4f6000(i);
                if (e != 0 && e->dead == 0 && e->owner == LOM_SLOT(vm) && *((char *)e + ( 2360 )) == side) {
                    int l = e->slot0.f5228b0(e->id, 0);
                    if (best < l)
                        best = l;
                }
            }
            int n = g->sp;
            if (n != 0) {
                n--;
                g->sp = n;
                lom_cst(8, &(g->stack[n].tag),  (1));
                lom_cst(8, &(g->stack[n].i),  (best));
                return;
            }
            g->error_code = 3;
        }
    }
    g->report();
    g->error_code = 0;
    g->error_aux = 0;
}
