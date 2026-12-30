#ifndef PF
#define PF(p, T, o) (*(T *)((char *)(p) + LOM_PFOFF(p, T, o)))
#endif
struct __attribute__((aligned(8))) G3DSv {
    unsigned tag;
    char lom_gap_0[4]; int i;
};
struct G3DVm {
    char p00[0x50];
    char lom_gap_0[80]; G3DSv *stack;
    int sp;
    char p58[0x90 - 0x58];
    char lom_gap_1[20]; int err;
    char lom_gap_2[4]; char p94[0xa4 - 0x94];
    char lom_gap_3[16]; int aux;
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void f4d09a0(unsigned, lom_svpay, int) __asm__("__ZN10GameScript12exec_checkedEj9lom_svpayi");
    void f4d05e0(unsigned, lom_svpay) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
};
extern G3DVm *game_script_vm;
inline void g3d_push1(G3DVm *vm, int x)
{ LOM_VIEW_battle_combat_script_22
    G3DSv v;
    v.tag = 1;
    v.i = x;
    if (vm->sp != 0) {
        G3DSv *s = vm->stack;
        int n = vm->sp - 1;
        vm->sp = n;
        s[n] = v;
    } else {
        vm->err = 3;
        vm->f4d4550();
        vm->err = 0;
        vm->aux = 0;
    }
}
