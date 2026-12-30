#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) Val {
#include "../../include/lom/lp64.h"
    int t;
    char lom_gap_0[4]; int v;
};
struct Gs {
    char p00[0x50];
    char lom_gap_0[80]; Val *stk;
    int sp;
    int lim;
    char p5c[0x90 - 0x5c];
    char lom_gap_1[20]; int err;
    char lom_gap_2[4]; char p94[0xa4 - 0x94];
    char lom_gap_3[16]; int aux;
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void f4d05e0(int a, lom_svpay b) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
    void f404ab0(int c) __asm__("__ZN10GameScript11raise_errorEi");
    void f41d1d0(int t, int v) __asm__("__ZN10GameScript4pushEj9lom_svpay");
    void f40adb0(Val *out) __asm__("__lom_abi_bc09d13cdd");
};
struct Mp {
    int f4a8960(int a, int b) __asm__("__ZN3Map9chebyshevEii");
};
struct __attribute__((aligned(8))) Sl {
    int w[19];
    int unit_get_sight_radius() __asm__("__ZN5G12Sl21unit_get_sight_radiusEv");
    int f525fc0() __asm__("__ZN5G12Sl7f525fc0Ev");
    int f5228b0(int a, int b) __asm__("__ZN4D2Rq14unit_get_levelEii");
char lom_gap_0[44]; };
struct __attribute__((aligned(8))) S12Tsp {
    char p00[0x1c];
    char lom_gap_0[28]; int loc;
    char lom_gap_1[4]; char p20[8];
    char lom_gap_2[8]; int f28;
    char lom_gap_3[4]; int f2c;
    char lom_gap_4[4]; unsigned flags;
    char lom_gap_5[4]; char p34[0x4c - 0x34];
    char lom_gap_6[24]; int n;
    char lom_gap_7[4]; char p50[0x68 - 0x50];
    char lom_gap_8[16]; int mode;
    char lom_gap_9[4]; char p6c[0xc4 - 0x6c];
    char lom_gap_10[88]; Sl slots[15];
    char p538[0x5d0 - 0x538];
    char lom_gap_11[68]; char f5d0;
    int f420580() __asm__("__ZN6ArmyQL18army_player_420580Ev");
    int f4c2330() __asm__("__ZN1S1fEv$0add5e03");
    unsigned f506100() __asm__("__ZN5G11Af25army_is_moving_stealthilyEv");
    int f506010(int m) __asm__("__ZN5G11Ar16army_thief_levelEi");
    int f5063b0(int m) __asm__("__ZN5G11Av22army_slot_value_5063b0Ei");
    int f522870() __asm__("__ZN5G11Sc16army_total_levelEv");
    int army_roll_stealth_detect(S12Tsp *o, int flag);
};
extern Gs *game_script_vm;
extern Mp g_5ae958;
extern int scrolling_percent_nonthief_proc, scrolling_percent_nonthief_proc_data, g_5a7c84, scroll_thief_percent_proc_data, combat_percent_thief_detecting_proc, combat_percent_thief_detecting_proc_data;
int __cdecl f504f00(int lo, int hi) __asm__("_game_rand_range");
int __cdecl f4026a0(Val *, int *, int *, int *) __asm__("__Z19script_value_decodePK11ScriptValuePiS2_Pf");
#define I(o) F[((o) - 0x10) / 4]
#define FL(o) (*(float *)&F[((o) - 0x10) / 4])
#ifdef __LP64__
#define VAL(o) (&popped)
#else
#define VAL(o) ((Val *)&F[((o) - 0x10) / 4])
#endif
#define PUSH(x, tmp) \
    do { \
        Gs *u_ = game_script_vm; \
        I(tmp) = (x); \
        if (u_->sp != 0) { \
            int n_ = --u_->sp; \
            Val *s_ = u_->stk; \
            s_[n_].t = 4; \
            s_[n_].v = I(tmp); \
        } else { \
            u_->f404ab0(3); \
        } \
    } while (0)
#define BAD(u) \
    do { \
        (u)->err = 0xe; \
        (u)->f4d4550(); \
        (u)->err = 0; \
        (u)->aux = 0; \
    } while (0)
#define DECODE(v, a2, a3) f4026a0(VAL(v), &I(0x20), &I(a2), &I(a3))
int S12Tsp::army_roll_stealth_detect(S12Tsp *o, int flag)
{
    int F[LOM_SZ(37, 48)];
#ifdef __LP64__
    Val popped;
#endif
    if (f420580()) {
        int mode_a = 0;
        if (f4c2330() > 0 && f506100() == 0) {
            if ((flags & 0x40000000) && mode != 1 && mode != 0xd)
                mode_a = 1;
            I(0x14) = f506010(1);
        } else {
            I(0x14) = f522870();
            mode_a = 2;
        }
        FL(0x14) = (float)I(0x14);
        I(0x18) = g_5ae958.f4a8960(loc, o->loc);
        FL(0x1c) = (float)I(0x18);
        I(0x10) = o->f5063b0(1);
        I(0x18) = o->f5063b0(0);
        FL(0x10) = (float)I(0x10) / I(0x18);
        if (mode_a == 1) {
            if (combat_percent_thief_detecting_proc) {
                do { Gs *u_ = game_script_vm; F[((0x28) - 0x10) / 4] = (F[((0x14) - 0x10) / 4]); if (u_->sp != 0) { int n_ = --u_->sp; Val *s_ = u_->stk; lom_cst(8, &(s_[n_].t),  (4)); lom_cst(8, &(s_[n_].v),  (F[((0x28) - 0x10) / 4])); } else { u_->f404ab0(3); } } while (0);
                do { Gs *u_ = game_script_vm; F[((0x28) - 0x10) / 4] = (F[((0x10) - 0x10) / 4]); if (u_->sp != 0) { int n_ = --u_->sp; Val *s_ = u_->stk; lom_cst(8, &(s_[n_].t),  (4)); lom_cst(8, &(s_[n_].v),  (F[((0x28) - 0x10) / 4])); } else { u_->f404ab0(3); } } while (0);
                do { Gs *u_ = game_script_vm; F[((0x28) - 0x10) / 4] = (F[((0x1c) - 0x10) / 4]); if (u_->sp != 0) { int n_ = --u_->sp; Val *s_ = u_->stk; lom_cst(8, &(s_[n_].t),  (4)); lom_cst(8, &(s_[n_].v),  (F[((0x28) - 0x10) / 4])); } else { u_->f404ab0(3); } } while (0);
                game_script_vm->f4d05e0(combat_percent_thief_detecting_proc, LOM_GPAY(combat_percent_thief_detecting_proc_data));
                Gs *u = game_script_vm;
                if (u->sp < u->lim) {
                    int i = ++u->sp;
                    VAL(0x24)->t = lom_cld ( 8 , & ( u->stk[i - 1].t) ) ;
                    VAL(0x24)->v = lom_cld ( 8 , & ( u->stk[i - 1].v) ) ;
                } else {
                    u->f404ab0(6);
                    VAL(0x24)->t = 0;
                    VAL(0x24)->v = I(0x34);
                }
                if (!DECODE(0x24, 0x14, 0x2c))
                    u->f404ab0(0xe);
            } else {
                I(0x20) = (int)((1.0f - -8.0f / FL(0x1c)) * (FL(0x14) * 70.0f / FL(0x10)));
            }
        } else if (mode_a == 0) {
            if (g_5a7c84) {
                do { Gs *u_ = game_script_vm; F[((0x28) - 0x10) / 4] = (F[((0x14) - 0x10) / 4]); if (u_->sp != 0) { int n_ = --u_->sp; Val *s_ = u_->stk; lom_cst(8, &(s_[n_].t),  (4)); lom_cst(8, &(s_[n_].v),  (F[((0x28) - 0x10) / 4])); } else { u_->f404ab0(3); } } while (0);
                do { Gs *u_ = game_script_vm; F[((0x28) - 0x10) / 4] = (F[((0x10) - 0x10) / 4]); if (u_->sp != 0) { int n_ = --u_->sp; Val *s_ = u_->stk; lom_cst(8, &(s_[n_].t),  (4)); lom_cst(8, &(s_[n_].v),  (F[((0x28) - 0x10) / 4])); } else { u_->f404ab0(3); } } while (0);
                do { Gs *u_ = game_script_vm; F[((0x28) - 0x10) / 4] = (F[((0x1c) - 0x10) / 4]); if (u_->sp != 0) { int n_ = --u_->sp; Val *s_ = u_->stk; lom_cst(8, &(s_[n_].t),  (4)); lom_cst(8, &(s_[n_].v),  (F[((0x28) - 0x10) / 4])); } else { u_->f404ab0(3); } } while (0);
                game_script_vm->f4d05e0(g_5a7c84, LOM_GPAY(scroll_thief_percent_proc_data));
                Gs *u = game_script_vm;
                u->f40adb0(VAL(0x24));
                if (!DECODE(0x24, 0x14, 0x2c))
                    BAD(u);
            } else {
                I(0x20) = (int)((1.0f - -6.0f / FL(0x1c)) * (FL(0x14) * 50.0f / FL(0x10)));
            }
        } else {
            if (scrolling_percent_nonthief_proc) {
                do { Gs *u_ = game_script_vm; F[((0x28) - 0x10) / 4] = (F[((0x14) - 0x10) / 4]); if (u_->sp != 0) { int n_ = --u_->sp; Val *s_ = u_->stk; lom_cst(8, &(s_[n_].t),  (4)); lom_cst(8, &(s_[n_].v),  (F[((0x28) - 0x10) / 4])); } else { u_->f404ab0(3); } } while (0);
                do { Gs *u_ = game_script_vm; F[((0x28) - 0x10) / 4] = (F[((0x10) - 0x10) / 4]); if (u_->sp != 0) { int n_ = --u_->sp; Val *s_ = u_->stk; lom_cst(8, &(s_[n_].t),  (4)); lom_cst(8, &(s_[n_].v),  (F[((0x28) - 0x10) / 4])); } else { u_->f404ab0(3); } } while (0);
                do { Gs *u_ = game_script_vm; F[((0x28) - 0x10) / 4] = (F[((0x1c) - 0x10) / 4]); if (u_->sp != 0) { int n_ = --u_->sp; Val *s_ = u_->stk; lom_cst(8, &(s_[n_].t),  (4)); lom_cst(8, &(s_[n_].v),  (F[((0x28) - 0x10) / 4])); } else { u_->f404ab0(3); } } while (0);
                game_script_vm->f4d05e0(scrolling_percent_nonthief_proc, LOM_GPAY(scrolling_percent_nonthief_proc_data));
                Gs *u = game_script_vm;
                u->f40adb0(VAL(0x24));
                if (!DECODE(0x24, 0x14, 0x2c))
                    BAD(u);
            } else {
                I(0x20) = (int)((1.0f - -3.0f / FL(0x1c)) * (FL(0x14) * 40.0f / FL(0x10)));
            }
        }
        if (flag && o->f5d0)
            I(0x20) += I(0x20);
        return f504f00(0, 100) < I(0x20);
    }
    I(0x14) = g_5ae958.f4a8960(loc, o->loc);
    FL(0x1c) = (float)I(0x14);
    I(0x10) = o->f5063b0(1);
    I(0x18) = o->f5063b0(0);
    FL(0x10) = (float)I(0x10) / I(0x18);
    I(0x14) = 0;
    if (n <= 0)
        return 0;
    I(0x2c) = (int)FL(0x1c);
    Sl *sl = &slots[0];
    for (;;) {
        if (I(0x2c) <= sl->unit_get_sight_radius()) {
            I(0x18) = sl->f5228b0(f28, I(0x14));
            FL(0x18) = (float)I(0x18);
            if (sl->f525fc0() == 2) {
                if (flags & 0x40000000) {
                    if (combat_percent_thief_detecting_proc) {
                        do { Gs *u_ = game_script_vm; F[((0x84) - 0x10) / 4] = (F[((0x18) - 0x10) / 4]); if (u_->sp != 0) { int n_ = --u_->sp; Val *s_ = u_->stk; lom_cst(8, &(s_[n_].t),  (4)); lom_cst(8, &(s_[n_].v),  (F[((0x84) - 0x10) / 4])); } else { u_->f404ab0(3); } } while (0);
                        do { Gs *u_ = game_script_vm; F[((0x64) - 0x10) / 4] = (F[((0x10) - 0x10) / 4]); if (u_->sp != 0) { int n_ = --u_->sp; Val *s_ = u_->stk; lom_cst(8, &(s_[n_].t),  (4)); lom_cst(8, &(s_[n_].v),  (F[((0x64) - 0x10) / 4])); } else { u_->f404ab0(3); } } while (0);
                        do { Gs *u_ = game_script_vm; F[((0x3c) - 0x10) / 4] = (F[((0x1c) - 0x10) / 4]); if (u_->sp != 0) { int n_ = --u_->sp; Val *s_ = u_->stk; lom_cst(8, &(s_[n_].t),  (4)); lom_cst(8, &(s_[n_].v),  (F[((0x3c) - 0x10) / 4])); } else { u_->f404ab0(3); } } while (0);
                        game_script_vm->f4d05e0(combat_percent_thief_detecting_proc, LOM_GPAY(combat_percent_thief_detecting_proc_data));
                        Gs *u = game_script_vm;
                        u->f40adb0(VAL(0x70));
                        if (!DECODE(0x70, 0x54, 0x9c))
                            BAD(u);
                    } else {
                        I(0x20) = (int)((2.0f - -2.0f / FL(0x1c)) * (FL(0x18) * 100.0f / FL(0x10)));
                    }
                } else {
                    if (g_5a7c84) {
                        do { Gs *u_ = game_script_vm; F[((0x44) - 0x10) / 4] = (F[((0x18) - 0x10) / 4]); if (u_->sp != 0) { int n_ = --u_->sp; Val *s_ = u_->stk; lom_cst(8, &(s_[n_].t),  (4)); lom_cst(8, &(s_[n_].v),  (F[((0x44) - 0x10) / 4])); } else { u_->f404ab0(3); } } while (0);
                        do { Gs *u_ = game_script_vm; F[((0x50) - 0x10) / 4] = (F[((0x10) - 0x10) / 4]); if (u_->sp != 0) { int n_ = --u_->sp; Val *s_ = u_->stk; lom_cst(8, &(s_[n_].t),  (4)); lom_cst(8, &(s_[n_].v),  (F[((0x50) - 0x10) / 4])); } else { u_->f404ab0(3); } } while (0);
                        do { Gs *u_ = game_script_vm; F[((0x5c) - 0x10) / 4] = (F[((0x1c) - 0x10) / 4]); if (u_->sp != 0) { int n_ = --u_->sp; Val *s_ = u_->stk; lom_cst(8, &(s_[n_].t),  (4)); lom_cst(8, &(s_[n_].v),  (F[((0x5c) - 0x10) / 4])); } else { u_->f404ab0(3); } } while (0);
                        game_script_vm->f4d05e0(g_5a7c84, LOM_GPAY(scroll_thief_percent_proc_data));
                        Gs *u = game_script_vm;
                        u->f40adb0(VAL(0x68));
                        if (!DECODE(0x68, 0x48, 0xa0))
                            BAD(u);
                    } else {
                        I(0x20) = (int)((1.0f - -2.0f / FL(0x1c)) * (FL(0x18) * 70.0f / FL(0x10)));
                    }
                }
            } else {
                if (scrolling_percent_nonthief_proc) {
                    I(0x7c) = I(0x18);
                    game_script_vm->f41d1d0(4, I(0x7c));
                    I(0x8c) = I(0x10);
                    game_script_vm->f41d1d0(4, I(0x8c));
                    do { Gs *u_ = game_script_vm; F[((0x98) - 0x10) / 4] = (F[((0x1c) - 0x10) / 4]); if (u_->sp != 0) { int n_ = --u_->sp; Val *s_ = u_->stk; lom_cst(8, &(s_[n_].t),  (4)); lom_cst(8, &(s_[n_].v),  (F[((0x98) - 0x10) / 4])); } else { u_->f404ab0(3); } } while (0);
                    game_script_vm->f4d05e0(scrolling_percent_nonthief_proc, LOM_GPAY(scrolling_percent_nonthief_proc_data));
                    Gs *u = game_script_vm;
                    u->f40adb0(VAL(0x30));
                    if (!DECODE(0x30, 0x24, 0x90))
                        u->f404ab0(0xe);
                } else {
                    I(0x20) = (int)((2.0f - -3.0f / FL(0x1c)) * (FL(0x18) * 50.0f / FL(0x10)));
                }
            }
            if (f504f00(0, 100) < I(0x20))
                return 1;
        }
        I(0x14)++;
        sl++;
        if (I(0x14) >= n)
            break;
    }
    return 0;
}
