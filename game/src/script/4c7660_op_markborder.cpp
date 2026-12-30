#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_markborder(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int d, c, b, e;
    float fc;
    int fx;
    GameScript *g = vm;
    ScriptValue v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &fx, &fc)) {
        g->throw_error(0xe);
        return;
    }
    v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &b, (int *)&fc, (float *)&fx)) {
        g->throw_error(0xe);
        return;
    }
    VM_POP_INTO(g, v);
    if (!script_value_decode(&v, &c, (int *)&fc, (float *)&fx)) {
        g->throw_error(0xe);
        return;
    }
    VM_POP_INTO(g, v);
    if (!script_value_decode(&v, &e, (int *)&fc, (float *)&fx)) {
        g->throw_error(0xe);
        return;
    }
    ((B4c5f90 *)&region_map)->region_map_mark_border_line(e, c, b, LOM_SLOT(vm));
}
