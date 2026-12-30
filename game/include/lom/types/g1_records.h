#pragma once

struct G1AMsg {
    int d[0x3b];
};

struct __attribute__((aligned(8))) G1ABody {
    int d[15];
char lom_gap_0[60]; };

struct G1AVm {
    char p00[0x50];
    char lom_gap_0[80]; struct __attribute__((aligned(8))) G1AVmSv { unsigned tag; char lom_gap_0[4]; int i; } *stack;
    int sp;
    char p58[0x6c - 0x58];
    char lom_gap_1[4]; int w6c;
    int w70;
    char lom_gap_2[4]; char p74[0x90 - 0x74];
    char lom_gap_3[12]; int err;
    char lom_gap_4[4]; char p94[0xa4 - 0x94];
    char lom_gap_5[16]; int aux;
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void f4d05e0(unsigned a, int *b) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
};

struct __attribute__((aligned(8))) G1ARec {
    char p00[0x104];
    char lom_gap_0[84]; unsigned f104;
    char lom_gap_1[4]; unsigned f108;
};
