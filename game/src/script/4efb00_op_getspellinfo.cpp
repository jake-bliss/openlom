#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c5.h"
void __cdecl op_getspellinfo(GameScript *vm)
{
    Cls4 obj((const Arg4 *)((char *)&g_584ae8 + (368)));
    *(int *)((char *)&obj + (128)) = (int)map_entity_table;
    struct Fr {
        ScriptValue v;
        float f1; float  f2;
        int x8c; int  x88;
    } fr;
    fr.v = ((W2c2VM *)vm)->pop_raise_inline();
    if (script_value_decode(&fr.v, &fr.x8c, (int *)&fr.f2, &fr.f1)) {
        fr.v = ((W2c2VM *)vm)->pop_raise_inline();
        if (script_value_decode(&fr.v, &fr.x88, (int *)&fr.f1, &fr.f2)) {
            char *t;
            if (fr.x88 == -2)
                t = (char *)&obj;
            else if (fr.x88 == -1)
                t = ((B482ac0 *)g_5aa12c)->f482ac0(*(int *)((char *)&g_584ae8 + (608)), 4);
            else
                t = ((B482ac0 *)g_5aa12c)->f482ac0(fr.x88, 4);
            if (t != 0) {
                ((W4c5B4ef8c0 *)t)->f4ef8c0(vm, fr.x8c);
                return;
            }
            vm->set_error_message(g_5731d8);
            if (vm->sp != 0) {
                do { int _n = (vm)->sp; if (_n != 0) { _n--; (vm)->sp = _n; lom_cst(8, &((vm)->stack[_n].tag),  ((1))); lom_sv_put((vm)->stack[_n], (0)); } else { (vm)->throw_error(3); } } while (0);
                return;
            }
            vm->throw_error(3);
            return;
        }
    }
    vm->throw_error(0xe);
}
