#pragma once
struct G9Lx {
    char p00[0x50];
    char lom_gap_0[80]; G9Sw *stk;
    int cur; int  cnt;
    char p5c[0x6c - 0x5c];
    char lom_gap_1[4]; int f6c; int  f70;
    char lom_gap_2[4]; char p74[0x88 - 0x74];
    char lom_gap_3[12]; int f88;
    char p8c[4];
    int err;
    char lom_gap_4[4]; char p94[0xa4 - 0x94];
    char lom_gap_5[16]; int aux;
    char lom_gap_6[4]; char pa8[0x764 - 0xa8];
    char lom_gap_7[800]; char f764[0x868 - 0x764];
    void *f868;
    char p86c[0x874 - 0x86c];
    char lom_gap_8[8]; lom_iptr f874; int f878; int  f87c;
    void script_lex_next_token(G9Sw *out, unsigned *key) __asm__("__ZN2Lx21script_lex_next_tokenEP3ValPc");
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void f4d05e0(unsigned a, int *b) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
    void f4d2ac0(unsigned a, int *b) __asm__("__ZN10GameScript13release_valueEj9lom_svpay");
    void script_raise_error_message(char *msg) __asm__("__ZN4G9Sx26script_raise_error_messageEPc");
    int f4d4a10(unsigned *key);
    void script_run_file(const char *name);
};
