#include "../../include/lom/unit.h"
#include "../../include/lom/game/video/events_video.h"
struct D2Po {
    char p00[0x104];
    char lom_gap_0[84]; unsigned f104;
    int *f108;
};
struct __attribute__((aligned(8))) D2Pq {
    char p00[8];
    char lom_gap_0[8]; int f8;
    int ev_pop_522080(D2Po *o, int a, int b);
};
int D2Pq::ev_pop_522080(D2Po *o, int a, int b)
{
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
    game_script_vm->f4d05e0(o->f104, o->f108);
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
        f8 = (int)*(float *)&t.i;
        return f8;
    case 2:
        f8 = t.i >> 8;
        return f8;
    case 1:
        f8 = t.i;
        return f8;
    default:
        v->err = 0xe;
        v->f4d4550();
        v->err = 0;
        v->aux = 0;
        f8 = 1;
        return f8;
    }
}
