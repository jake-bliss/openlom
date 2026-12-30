#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/hud_time.h"
#include "../../include/lom/lp64.h"
struct __attribute__((aligned(8))) D3Sv434680 {
    int tag;
    char lom_gap_0[4]; int i;
};
struct D3Vm434680 {
    char p00[0x50];
    char lom_gap_0[80]; D3Sv434680 *f50;
    int f54;
    int f58;
    char p5c[0x34];
    char lom_gap_1[20]; int f90;
    char lom_gap_2[4]; char p94[0x10];
    char lom_gap_3[16]; int fa4;
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void f4d05e0(int a, lom_svpay b) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
};
struct D3Bar434680 {
    int f0, f4, f8, fc;
};
struct D3It434680 {
    char p0[4];
    char f4;
    int f434100() __asm__("__ZN4E1It13item_dispatchEv");
    void barter_item_get(int *a, int *b, int *c, int *d) __asm__("__ZN8G2aBItem15barter_item_getEPiS0_S0_S0_");
    int barter_item_market_value(lom_iptr bt, int a);
};
extern D3Vm434680 *game_script_vm;
extern int g_578a60;
extern int g_578a64;
int f432ae0(int a, int b, int c, int d) __asm__("__Z16barter_pack_itemiiii");
int f4026a0(int *a, int *b, int *c, int *d) __asm__("__Z19script_value_decodePK11ScriptValuePiS2_Pf");
#define D3PUSH(val)                                                           \
    do {                                                                      \
        D3Sv434680 sv;                                                        \
        sv.tag = 1;                                                           \
        sv.i = (val);                                                         \
        D3Vm434680 *v = game_script_vm;                                             \
        if (v->f54 != 0) {                                                    \
            D3Sv434680 *s = v->f50;                                           \
            int n = v->f54 - 1;                                               \
            v->f54 = n;                                                       \
            s[n] = sv;                                                        \
        } else {                                                              \
            v->f90 = 3;                                                       \
            v->f4d4550();                                                     \
            v->f90 = 0;                                                       \
            v->fa4 = 0;                                                       \
        }                                                                     \
    } while (0)
int D3It434680::barter_item_market_value(lom_iptr bt, int a)
{
    D3It434680 *self = this;
    if (self->f4 == 0)
        return 0;
    int other = ((D3Bar434680 *)bt)->f8;
    if (a == other)
        other = ((D3Bar434680 *)bt)->fc;
    bt = other;
    int me = self->f434100();
    D3PUSH(a);
    D3PUSH(bt);
    D3PUSH(me);
    int l10, l14, l18, l1c;
    self->barter_item_get(&l10, &l14, &l18, &l1c);
    int r = f432ae0(l10, l14, l18, l1c);
    D3PUSH(r);
    game_script_vm->f4d05e0(g_578a60, LOM_GPAY(g_578a64));
    D3Vm434680 *v = game_script_vm;
    D3Sv434680 t;
    int res;
    if (v->f54 < v->f58) {
        D3Sv434680 *s = v->f50;
        int i = ++v->f54;
        t = s[i - 1];
    } else {
        v->f90 = 6;
        v->f4d4550();
        v->f90 = 0;
        v->fa4 = 0;
        t.tag = 0;
    }
    if (f4026a0((int *)&t, &res, (int *)&self, (int *)&bt) == 0) {
        v->f90 = 0xe;
        v->f4d4550();
        v->f90 = 0;
        v->fa4 = 0;
        return 1;
    }
    return res;
}
