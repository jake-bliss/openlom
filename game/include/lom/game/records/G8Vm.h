#pragma once
struct G8Vm {
    char p0[0x50];
    char lom_gap_0[80]; int *st;
    int cnt;
    int f58;
    char p5c[0x6c - 0x5c];
    char lom_gap_1[4]; int f6c; int  f70;
    void f404ab0(int c) __asm__("__ZN10GameScript11raise_errorEi");
    void f4d05e0(int a, lom_svpay b) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
    void f4d09a0(int a, lom_svpay b, int c) __asm__("__ZN10GameScript12exec_checkedEj9lom_svpayi");
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
};
