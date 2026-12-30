#include "../../include/lom/unit.h"
#include "../../include/lom/game/video/events_video.h"
extern unsigned unit_barter_value_proc;
extern int *unit_barter_value_proc_payload;
int __stdcall unit_eval_barter_value(int a, int b)
{
    if ((char)unit_barter_value_proc != 6 || (unit_barter_value_proc & 0x100) != 0)
        return 1;
    D2Vm *v = game_script_vm;
    D2Sv pv;
    pv.tag = 1;
    pv.i = a;
    if (v->sp != 0) {
        D2Sv *st = v->stack;
        int n = v->sp - 1;
        v->sp = n;
        st[n] = pv;
    } else {
        v->err = 3;
        v->f4d4550();
        v->err = 0;
        v->aux = 0;
    }
    v = game_script_vm;
    pv.tag = 1;
    pv.i = b;
    if (v->sp != 0) {
        D2Sv *st = v->stack;
        int n = v->sp - 1;
        v->sp = n;
        st[n] = pv;
    } else {
        v->err = 3;
        v->f4d4550();
        v->err = 0;
        v->aux = 0;
    }
    game_script_vm->f4d05e0(unit_barter_value_proc, unit_barter_value_proc_payload);
    v = game_script_vm;
    D2Sv t;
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
    switch (t.tag & 0xff) {
    case 4:
        return (int)*(float *)&t.i;
    case 2:
        return t.i >> 8;
    case 1:
        return t.i;
    default:
        v->err = 0xe;
        v->f4d4550();
        v->err = 0;
        v->aux = 0;
    }
    return 1;
}
