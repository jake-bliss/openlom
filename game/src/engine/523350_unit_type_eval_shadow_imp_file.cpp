#include "../../include/lom/unit.h"
#ifdef __LP64__
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
extern GameScript *game_script_vm;
struct __attribute__((aligned(8))) D2Rl {
    char p00[0x2c];
    char lom_gap_0[44]; unsigned f2c;
    char lom_gap_1[4]; int f30;
    lom_uptr unit_type_eval_shadow_imp_file(int param);
};
lom_uptr D2Rl::unit_type_eval_shadow_imp_file(int param)
{
    if (f2c == 0)
        return 0;
    ScriptValue sv = PF(this, ScriptValue, 88);
    if ((char)sv.tag == 6 && (sv.tag & 0x100) == 0)
        vm_push_tp(game_script_vm, 1, param);
    game_script_vm->exec_value_sv(sv);
    ScriptValue t;
    VM_POP_INTO(game_script_vm, t);
    if ((t.tag & 0xff) == 0)
        return 0;
    return (t.tag & 0xff) == 8 ? (lom_uptr)t.p : 0;
}
#else
#include "../../include/lom/game/video/events_video.h"
struct D2Rl {
    char p00[0x2c];
    unsigned f2c;
    int f30;
    unsigned unit_type_eval_shadow_imp_file(int param);
};
unsigned D2Rl::unit_type_eval_shadow_imp_file(int param)
{
    D2Vm *v;
    D2Sv t;
    D2Sv pv;
    if (f2c == 0)
        return 0;
    t.i = f30;
    if ((char)f2c == 6 && (f2c & 0x100) == 0) {
        v = game_script_vm;
        if (v->sp != 0) {
            D2Sv *st = v->stack;
            int n = v->sp - 1;
            v->sp = n;
            pv.tag = 1;
            pv.i = param;
            st[n] = pv;
        } else {
            v->err = 3;
            v->f4d4550();
            v->err = 0;
            v->aux = 0;
        }
    }
    game_script_vm->f4d05e0(f2c, (int *)f30);
    v = game_script_vm;
    if (v->sp < v->lim) {
        D2Sv *st = v->stack;
        int n = v->sp + 1;
        v->sp = n;
        t = st[n - 1];
    } else {
        v->err = 6;
        v->f4d4550();
        v->err = 0;
        v->aux = 0;
        t.tag = 0;
    }
    if ((t.tag & 0xff) == 0)
        return 0;
    return *(volatile int *)&t.i & (((t.tag & 0xff) != 8) - 1);
}
#endif
