#pragma once
struct G9Vm {
    char p0[0x50];
    char lom_gap_0[80]; int *st;
    int cnt;
    char p58[0x6c - 0x58];
    char lom_gap_1[4]; int f6c; int  f70;
    char lom_gap_2[4]; char p74[0x90 - 0x74];
    char lom_gap_3[12]; int f90;
    char lom_gap_4[4]; char p94[0xa4 - 0x94];
    char lom_gap_5[16]; int fa4;
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void f4d05e0(unsigned tag, int *p) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
    void f4ecc30(int v);
};
