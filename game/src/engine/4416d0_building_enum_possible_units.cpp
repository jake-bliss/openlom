#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
extern int g_5cd2f0;
struct Q : GameScript {
    void x(int, int);
};
struct Self {
    void building_enum_possible_units(Q *vm, int a, lom_svpay b);
    int f(int, int, int *, int) __asm__("__ZN4Self24building_check_hire_costEiiPii");
};
void Self::building_enum_possible_units(Q *vm, int a, lom_svpay b)
{
    int loc[5];
    int n = g_5cd2f0;
    for (int i = 0; i < n; i++) {
        int r1 = f(i, 1, loc, 1);
        if (!(f(i, 0, loc, 1) || r1))
            continue;
        int sp = vm->sp;
        if (sp != 0) {
            vm->sp = --sp;
            int *s = PF(vm, int *, 160);
            lom_cst(8, &(s[(((lom_ix(sp * 2) * 4 - 0) / 8 * 16 + 0) / 4)]),  (1));
            lom_cst(8, &(s[(((lom_ix(sp * 2 + 1) * 4 - 4) / 8 * 16 + 8) / 4)]),  (i));
        } else {
            vm->error_code = 3;
            vm->script_report_current_error();
            vm->error_code = 0;
            vm->error_aux = 0;
        }
#ifdef __LP64__
        ScriptValue v;
        v.tag = a;
        LOM_SVW(v, b);
        ((GameScript *)vm)->exec_value_sv(v);
#else
        vm->x(a, b);
#endif
        int r = vm->exit_flag;
        vm->exit_flag = vm->quit_flag;
        if (r != 0)
            break;
    }
}
#ifdef __LP64__
extern "C" void lom_scan_4416d0(void *self, void *vm, int tag, lom_svpay pay)
{
    ((Self *)self)->building_enum_possible_units((Q *)vm, tag, pay);
}
#endif
