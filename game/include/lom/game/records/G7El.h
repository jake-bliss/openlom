#pragma once
struct __attribute__((aligned(8))) G7El {
    int w0;
    int w4;
    char p08[4];
    int wc;
    char p10[4];
    int w14;
    int w18; int  w1c;
    int w20; int  w24; int  w28;
    char b2c;
    int w30; int  w34;
    int n38;
    signed char b3c[4];
    signed char b40[4];
    char p44[4];
    int w48; char lom_gap_0[4]; int  w4c;
    char lom_gap_1[4]; int w50;
    int w54;
    void bolt_render();
    void bolt_draw_jagged(int a, int b, int c, int d);
    void bolt_draw_line(int a, int b, int c, int d);
    G7El();
    ~G7El();
    G7El *bolt_ctor();
    static void *operator new[](__SIZE_TYPE__ n) { return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) { eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
    void f51bc30() __asm__("__Z7op_noopP10GameScript");
    void f4a2d80(int on);
};
