#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
extern char g_555f38[];
int J1Xe430560::f430560()
{
    if (g_555f34 == 0)
        return 0;
    unsigned tag = f20;
    int val = f24;
    if ((char)tag != 6)
        return 0;
    if (tag & 0x100)
        return 0;
    J1Vq *v = (J1Vq *)game_script_vm;
    int mark = v->fa78;
    v->f4d05e0(tag, LOM_SVP(LOM_I2P(void *, f24)));
    v = (J1Vq *)game_script_vm;
    unsigned t;
    if (v->sp < v->lim) {
        int i = v->sp + 1;
        v->sp = i;
        t = lom_cld(8, &(v->stk[i - 1].tag));
        val = v->stk[i - 1].val;
    } else {
        v->err = 6;
        v->f4d4550();
        v->err = 0;
        v->aux = 0;
        t = 0;
    }
    int res;
    int ok;
    switch (t & 0xff) {
    case 1:
        res = val;
        ok = 1;
        break;
    case 2:
        res = val >> 8;
        ok = 1;
        break;
    case 4:
        res = (int)*(float *)&val;
        ok = 1;
        break;
    default:
        v->f404ab0(0xe);
        ok = 0;
    }
    if (mark == ((J1Vq *)game_script_vm)->fa78 && ok)
        return res != f28;
    ((J1Sn5047e0 *)&g_584ae8)->f5047e0((lom_iptr)g_555f38, (lom_iptr)g_555f64, 0);
    v = (J1Vq *)game_script_vm;
    if (v->sp != 0) {
        int i = v->sp - 1;
        v->sp = i;
        lom_cst(8, &(v->stk[i].tag),  (1));
        v->stk[i].val = f28;
    } else {
        v->err = 3;
        v->f4d4550();
        v->err = 0;
        v->aux = 0;
    }
    v = (J1Vq *)game_script_vm;
    if (v->sp < v->lim) {
        int i = v->sp + 1;
        v->sp = i;
        f20 = lom_cld(8, &(v->stk[i - 1].tag));
        f24 = v->stk[i - 1].val;
    } else {
        v->err = 6;
        v->f4d4550();
        v->err = 0;
        v->aux = 0;
        f20 = 0;
        f24 = val;
    }
    return 0;
}
