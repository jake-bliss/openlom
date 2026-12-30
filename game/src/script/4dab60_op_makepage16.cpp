#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_makepage16(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int x;
    float fc, f10;
    GameScript *g = vm;
    ScriptValue v = g->pop_inline();
    if (!vmc_dec_int(&v, &x)) {
        g->raise_error(0xe);
        return;
    }
    v = g->pop_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), (int *)&f10, &fc)) {
        g->error_code = 0xe;
        goto report;
    }
    {
        int r = ((B491cd0 *)imp_table)->graphic_new_page(LOM_SLOT(vm), x, 1);
        do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (r)); } else { (g)->throw_error(3); } } while (0);
        return;
    }
report:
    g->report();
    g->error_code = 0;
    g->error_aux = 0;
}
