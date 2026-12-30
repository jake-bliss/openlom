#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/lp64.h"
struct B4f1b50 { void f4f1b50(GameScript *, int) __asm__("__ZN5G10Fz25spell_cast_data_pop_fieldEPvi"); };
void __cdecl op_setcastdata(GameScript *vm)
{
    ScriptValue a = vm->pop_inline();
    if ((char)a.tag != 0) {
        ScriptValue b = vm->pop_inline();
        int id;
        if (!vmc_dec_int(&b, &id)) {
            vm->throw_error(0xe);
            return;
        }
        if (vm->sp != 0) {
            ScriptValue *st = vm->stack;
            int n = --vm->sp;
            lom_cst(8, &(st[n].tag),  (a.tag));
            LOM_SVW(st[n], LOM_SVV(a));
        } else {
            vm->throw_error(3);
        }
        ((B4f1b50 *)spell_cast_data)->f4f1b50(vm, id);
    }
}
