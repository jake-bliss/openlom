#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h.h"
#include "../../include/lom/lp64.h"
void __cdecl op_findemptylocation(GameScript *vm)
{
    int x1, x2;
    {
        ScriptValue a = ((OhVM *)vm)->pop_raise_inline();
        int f; float g;
        if (!script_value_decode(&a, &x1, &f, &g)) { vm->throw_error(0xe); return; }
    }
    {
        ScriptValue b = ((OhVM *)vm)->pop_raise_inline();
        int f; float g;
        if (!script_value_decode(&b, &x2, &f, &g)) { vm->throw_error(0xe); return; }
    }
    if (x2 < 0 || x2 >= g_state.map.loc_count) {
        do { int _n = (vm)->sp; if (_n != 0) { _n--; (vm)->sp = _n; lom_cst(8, &((vm)->stack[_n].tag),  ((8))); lom_sv_put((vm)->stack[_n], (lom_svp(msg_invalid_location))); } else { (vm)->throw_error(3); } } while (0);
        return;
    }
    int r = ((OhMap2 *)&g_state.map)->f4a6f60(x2, x1);
    do { int _n = (vm)->sp; if (_n != 0) { _n--; (vm)->sp = _n; lom_cst(8, &((vm)->stack[_n].tag),  ((1))); lom_sv_put((vm)->stack[_n], (r)); } else { (vm)->throw_error(3); } } while (0);
}
