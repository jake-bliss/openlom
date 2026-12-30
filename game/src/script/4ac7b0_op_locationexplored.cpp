#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/lp64.h"
void __cdecl op_locationexplored(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int b;
    float fc, f10;
    GameScript *g = vm;
    ScriptValue v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), (int *)&fc, &f10)) {
        g->error_code = 0xe;
        goto report;
    }
    v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &b, (int *)&f10, &fc)) {
        g->error_code = 0xe;
        goto report;
    }
    {
        int r = ((B4abe50 *)g_5ae958)->map_loc_is_explored(b, LOM_SLOT(vm));
        do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (-(r != 0))); } else { (g)->throw_error(3); } } while (0);
        return;
    }
report:
    g->report();
    g->error_code = 0;
    g->error_aux = 0;
}
