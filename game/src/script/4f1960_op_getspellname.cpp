#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h_c.h"
#include "../../include/lom/lp64.h"
void __cdecl op_getspellname(GameScript *vm)
{
    int x;
    {
        ScriptValue a = ((OhcVM *)vm)->pop_raise_inline();
        int f; float g;
        if (!script_value_decode(&a, &x, &f, &g)) { vm->throw_error(0xe); return; }
    }
    int *e = ((OhcSpTab *)spell_table)->f4efe80(x);
    if (e == 0) {
        vm->set_error_message(g_57323c);
        goto empty;
    }
    {
#ifdef __LP64__
        char *n = *(char **)&e[(10)];
        if (n == 0)
            goto empty;
        VM_PUSH_LOCALVAL(vm, 8, LOM_SVP(n));
#else
        int n = e[5];
        if (n == 0)
            goto empty;
        VM_PUSH_LOCALVAL(vm, 8, n);
#endif
        return;
    }
empty:
    VM_PUSH_LOCALVAL(vm, 8, LOM_SVP(g_573238));
}
