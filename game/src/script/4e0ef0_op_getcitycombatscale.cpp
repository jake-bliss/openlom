#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2b.h"
void __cdecl op_getcitycombatscale(GameScript *vm)
{
    struct { int a; int b; int c; } buf;
    if (!((B505a50 *)&g_584ae8)->f505a50((int *)&buf)) {
        vm->set_error_message(msg_failed);
        VM_PUSH_LOCALVAL(vm, 1, 0);
    } else {
        buf.c = buf.a;
        do { int _n = (vm)->sp; if (_n != 0) { _n--; (vm)->sp = _n; lom_cst(8, &((vm)->stack[_n].tag),  ((4))); lom_sv_put((vm)->stack[_n], (buf.c)); } else { (vm)->throw_error(3); } } while (0);
    }
}
