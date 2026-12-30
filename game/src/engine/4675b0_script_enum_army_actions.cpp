#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_script.h"
#include "../../include/lom/types/script_env.h"
#include "../../include/lom/lp64.h"
struct G3QVm : GameScript {
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void f4d05e0(unsigned, lom_svpay) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
};
struct G3QTgt {
    int art_unit_can_use_spell(int, int, int) __asm__("__ZN7G1DItem22art_unit_can_use_spellEiii");
};
extern int g_5cd2f0;
extern char *g_5cd2f4;
struct __attribute__((aligned(8))) G3QUnit {
    char p[0x28];
    char lom_gap_0[40]; int f28;
    char lom_gap_1[4]; char p2c[0xc4 - 0x2c];
    char lom_gap_2[144]; int fc4;
    G3QTgt *f428c10();
    G3QTgt *f428c40();
    void script_enum_army_actions(unsigned a, lom_svpay b, G3QVm *vm);
};
struct G3QAb {
    G3QTgt *f428c10() __asm__("__ZN6G1DS1223art_list_find_left_handEv");
    G3QTgt *f428c40() __asm__("__ZN6G1DS1324art_list_find_right_handEv");
};
void G3QUnit::script_enum_army_actions(unsigned a, lom_svpay b, G3QVm *vm)
{
    struct {
        int a, b, c;
        short d;
        short pad[3];
        int v[17];
    } L;
    unsigned char *F = (unsigned char *)&L;
    L.a = 0;
    L.b = 0;
    L.c = 0;
    L.d = 0;
    int *pp = &fc4;
    G3QAb *ab = (G3QAb *)pp;
    int idx = *pp;
    char *u;
    if (idx < 0 || idx >= g_5cd2f0 || g_5cd2f4 == 0) u = 0;
    else u = g_5cd2f4 + ((lom_ix(idx * 1000) - 0) / 1000 * 1104 + 0);
    unsigned fl = PF(u, unsigned, 40);
    if (fl & 0x40) { F[0] = 1; L.v[0] = 2; }
    if (fl & 0x80) { F[1] = 1; L.v[1] = 7; }
    if (fl & 0x200) { F[3] = 1; L.v[3] = 0x15; }
    if (fl & 0x400) { F[4] = 1; L.v[4] = 0x17; }
    if (fl & 0x800) { F[5] = 1; L.v[5] = 6; }
    if (fl & 0x1000) { F[6] = 1; L.v[6] = 0x12; }
    if (fl & 0x2000) { F[7] = 1; L.v[7] = 0x1a; }
    if (fl & 0x4000) { F[8] = 1; L.v[8] = 0x1b; }
    if (fl & 0x8000) {
        G3QTgt *t = ab->f428c10();
        if (t != 0 && t->art_unit_can_use_spell(f28, 0, 1) != 0) { F[9] = 1; L.v[9] = 0x1c; }
    }
    if (PF(u, unsigned, 40) & 0x10000) {
        G3QTgt *t = ab->f428c40();
        if (t != 0 && t->art_unit_can_use_spell(f28, 0, 1) != 0) { F[10] = 1; L.v[10] = 0x1d; }
    }
    if (PF(u, unsigned, 40) & 0x400000) { F[11] = 1; L.v[11] = 0x18; }
    if (PF(u, unsigned, 40) & 0x800000) { F[12] = 1; L.v[12] = 0x19; }
    for (int i = 0; i < 14; i++) {
        if (F[i] == 1) {
            int val = L.v[i];
            ScriptValue s;
            s.tag = 1;
            s.i = val;
            if (vm->sp != 0) {
                int n = vm->sp - 1;
                vm->sp = n;
                vm->stack[n] = s;
            } else {
                vm->error_code = 3;
                vm->f4d4550();
                vm->error_code = 0;
                vm->error_aux = 0;
            }
            vm->f4d05e0(a, b);
            int t = vm->exit_flag;
            vm->exit_flag = vm->quit_flag;
            if (t != 0) return;
        }
    }
}
