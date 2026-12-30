#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
extern unsigned script_attack_proc;
extern int *script_attack_proc_value;
struct D2Q : G12Z7 {
    int bt_swap_target(int other);
};
int D2Q::bt_swap_target(int other)
{
    GameScript *v;
    ScriptValue pv;
    int a;
    lom_uptr c = ((G12Cb *)&g_5aa12c)->f482ac0(other, 0);
    if (c == 0)
        return 0;
    a = sel_get_current_army_id();
    if (a == -1 || a == other)
        return 0;
    c = ((G12Cb *)&g_5aa12c)->f482ac0(a, 0);
    if (c == 0)
        return 0;
    if (((G12Un48 *)c)->f420620() != 0)
        return 0;
    v = (GameScript *)game_script_vm;
    pv.tag = 1;
    pv.i = a;
    if (v->sp != 0) {
        ScriptValue *st = v->stack;
        int n = v->sp - 1;
        v->sp = n;
        st[n] = pv;
    } else {
        v->error_code = 3;
        v->script_report_current_error();
        v->error_code = 0;
        v->error_aux = 0;
    }
    v = (GameScript *)game_script_vm;
    pv.tag = 1;
    pv.i = other;
    if (v->sp != 0) {
        ScriptValue *st = v->stack;
        int n = v->sp - 1;
        v->sp = n;
        st[n] = pv;
    } else {
        v->error_code = 3;
        v->script_report_current_error();
        v->error_code = 0;
        v->error_aux = 0;
    }
    ((G12Vm *)game_script_vm)->f4d05e0(script_attack_proc, script_attack_proc_value);
    return 1;
}
