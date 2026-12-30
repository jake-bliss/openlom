#pragma once
struct G9Ib {
    int n;
    G9Ir r;
    int a[6];
    lom_iptr f2c;
    lom_iptr f30;
    lom_iptr b[6];
    lom_iptr c[6];
    int f64; char lom_gap_0[4]; int  f68;
    char lom_gap_1[4]; int f6c;
    double f70;
    int e[6];
    int g[6];
    int fa8; int  fac;
    char pb0[0xcc - 0xb0];
    int fcc; int  fd0; int  fd4;
    char pd8[0x150 - 0xd8];
    int f150; int  f154;
    G9Ib(int *src);
    void f4eb680(int dx, int dy);
    void ui_slider_bar_compute_edges() __asm__("__ZN4G9Lo27ui_slider_bar_compute_edgesEv");
};
