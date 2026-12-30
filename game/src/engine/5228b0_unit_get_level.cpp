#include "../../include/lom/unit.h"
#include "../../include/lom/game/video/events_video.h"
struct D2Ud {
    char p00[0x14c];
    char lom_gap_0[92]; unsigned f14c;
    int *f150;
};
struct __attribute__((aligned(8))) D2Rq {
    char p00[0x48];
    char lom_gap_0[40]; int f48;
    D2Ud *f521e00() __asm__("__ZN5G11Id20unit_type_get_recordEv");
    int unit_get_level(int a, int b);
};
int D2Rq::unit_get_level(int a, int b)
{
    if (f48 < 0) {
        D2Ud *d = f521e00();
        if (d == 0)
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
        game_script_vm->f4d05e0(d->f14c, d->f150);
        f48 = 1;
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
            f48 = (int)*(float *)&t.i;
            return f48;
        case 2:
            f48 = t.i >> 8;
            return f48;
        case 1:
            f48 = t.i;
            return f48;
        default:
            v->err = 0xe;
            v->f4d4550();
            v->err = 0;
            v->aux = 0;
        }
    }
    return f48;
}
