#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_aimedattackorder(GameScript *vm)
{
    int b;
    struct { int a; float g; int f; ScriptValue v; } T;
    char *o1, *o2;
    T.v = ((W2c3VM *)vm)->pop_raise_inline();
    if (!script_value_decode(&T.v, &T.a, &T.f, &T.g))
        goto bad;
    T.v = ((W2c3VM *)vm)->pop_raise_inline();
    if (script_value_decode(&T.v, &b, (int *)&T.g, (float *)&T.f))
        goto ok;
bad:
    vm->error_code = 0xe;
    vm->report();
    vm->error_code = 0;
    vm->error_aux = 0;
    return;
ok:
    o1 = ((B482ac0 *)g_5aa12c)->f482ac0(b, 0);
    o2 = ((B482ac0 *)g_5aa12c)->f482ac0(T.a, 0);
    if (o1 != 0 && o2 != 0) {
        ((B405130 *)g_5aa12c)->f405130(o1, o2);
        return;
    }
    vm->set_error_message(msg_army_not_found);
}
