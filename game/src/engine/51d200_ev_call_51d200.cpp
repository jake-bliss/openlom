#include "../../include/lom/unit.h"
#include "../../include/lom/game/video/events_video.h"
#include "../../include/lom/lp64.h"
extern int g_573be0;
struct __attribute__((aligned(8))) D2Ec {
    int a0; char lom_gap_0[4]; int  a4;
    char lom_gap_1[4]; char p08[0x68 - 8];
    char lom_gap_2[52]; int f68;
    int ev_call_51d200(D2Sv *out, int k);
};
int D2Ec::ev_call_51d200(D2Sv *out, int k)
{
    D2Vm *v = game_script_vm;
    g_573be0 = f68;
    D2Sv pv;
    pv.tag = 1;
    pv.i = k;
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
    game_script_vm->f4d09a0(a0, LOM_SVSTORED(a4), 0);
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
    *out = t;
    return (char)t.tag == 6 && (t.tag & 0x100) == 0;
}
