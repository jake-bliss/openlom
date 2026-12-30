#pragma once
struct G6Sn {
    G6Rs *a0;
    int *a4;
    int a8;
    char lom_gap_0[4]; unsigned char ac;
    char pd[0x110 - 0xd];
    lom_iptr a110; int a114; int  a118;
    lom_iptr a11c;
    int a120;
    G6Sn(lom_iptr a, lom_iptr b);
    ~G6Sn();
    void imp_reset();
    void imp_free();
    void f49ab90(int v);
    void f49b450(lom_iptr a, lom_iptr b) __asm__("__ZN4E2Sn7sn_loadEPhPi");
    int imp_load_palette();
};
