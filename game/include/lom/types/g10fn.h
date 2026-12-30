#pragma once

struct G10Fn : G5Win2 {
    int dialog_contains_child(int);
    void dialog_set_focus_item(int);
};

struct G10Lh {
    void f4903e0();
};

struct G10Lr {
    unsigned char pad000[28];
    char lom_gap_0[28]; G10Rc *arr;
    unsigned char pad020[4];
    char lom_gap_1[4]; int field024;
    void f4fbe20();
};

struct G10Ps {
    unsigned char pad000[368];
    int k170;
    unsigned char pad174[68];
    int mode;
    unsigned char pad1bc[143592];
    int sel;
    unsigned char pad232a8[9120];
    int f502e40();
    void f502eb0(int, int, int, int);
};

struct G10Rw {
    G10Rc * dialog_bounds(G10Rc *);
    void dialog_paint(void *);
    void dialog_redraw_items(unsigned long, int);
};

struct G10Sl2 {
    int field000[22];
    Surf field058;
    int field078[2];
    void dialog_allocate_items(int);
    void dialog_clear_items();
    int dialog_has_items();
    void dialog_destroy_items();
    int dialog_set_info(int, int, int, int, lom_iptr, int, lom_iptr, int, lom_iptr, int, lom_iptr);
    int dialog_add_blank_item();
    int dialog_set_item(int, int, int, int, int, lom_iptr, int, lom_iptr, int, lom_iptr);
    int dialog_add_item(int, int, int, int, lom_iptr, int, lom_iptr, int, lom_iptr);
    int dialog_find_widget_at(int, int, int, lom_iptr);
};

struct G10Sm {
    void cursor_show_system();
};

struct __attribute__((aligned(8))) G10Wc {
    unsigned char pad000[620];
    char lom_gap_0[212]; unsigned hwnd;
    void f500bb0();
};

struct G11Gr {
    ~G11Gr(); virtual void scalar_dtor_slot(unsigned);
    unsigned char pad004[416];
    int field1a4;
    int field1a8;
    int field1ac;
    int field1b0;
    int field1b4;
    unsigned char pad1b8[36];
    int field1dc;
    int field1e0;
    int field1e4;
    int field1e8;
    int field1ec;
    int field1f0;
    int field1f4;
    int field1f8;
    int field1fc;
    int field200;
    unsigned char pad204[16];
    int field214;
    int field218;
    int field21c;
    int f220;
    unsigned char pad224[8];
    int ox[9];
    int oy[9];
    int field274;
    int field278;
    int field27c;
    int field280;
    Surf pl;
    unsigned char pad2a4[131072];
    int field202a4;
    int field202a8;
    void **rows;
    unsigned char pad202b0[24];
    int field202c8;
    void f5185a0();
    int f518630(int, int, int, int, int, int);
    int f518690(int, int, int, int, int, int);
    int f5186f0(int, int, int, int, int, int);
    int f518750(int, int, int, int, int, int);
    int f5187b0(int, int, int, int, int, int);
    int f5188a0(int, int, int, int, int, int);
    int f518970(int, int, int, int, int, int);
    int f518a50(int, int, int, int, int, int);
};

struct G11Gr_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2(int);
    unsigned char pad004[468];
    int field1d8;
    int f1dc;
    unsigned char pad1e0[4];
    int field1e4;
    int field1e8;
    int field1ec;
    int field1f0;
    unsigned char pad1f4[8];
    int field1fc;
    int field200;
    int field204;
    int field208;
    unsigned char pad20c[20];
    int f220;
    unsigned char pad224[4];
    int field228[9];
    int field24c[9];
    unsigned char pad270[16];
    int field280;
    int f284;
    unsigned char pad288[131104];
    void **field202a8;
    int field202ac;
    unsigned char pad202b0[12];
    int field202bc;
    int field202c0;
    int f202c4;
    int field202c8;
    int f518540(int);
    int f518b20(int, int, int, int);
    int f518ba0(int, int);
    int f518c50(int, int, int);
};

struct G11Rs2 {
    int field000;
    int field004;
    int field008;
    int *tab;
    int field010;
    char lom_gap_0[4]; int field014;
    char lom_gap_1[4]; int field018;
    char lom_gap_2[4]; int field01c;
    char lom_gap_3[4]; int field020;
    char lom_gap_4[4]; int field024;
    char lom_gap_5[4]; int field028;
    int field02c;
    int field030;
    char lom_gap_6[4]; int field034;
    char lom_gap_7[4]; int field038;
    char lom_gap_8[4]; int field03c;
    char field040[276];
    int *arr;
    int field158;
    void f508b00();
};

struct __attribute__((aligned(8))) G11Vw {
    unsigned char pad000[420];
    char lom_gap_0[4]; int ox;
    int oy;
    unsigned char pad1ac[4];
    int vx;
    int vy;
    unsigned char pad1b8[52];
    int field1ec;
    int field1f0;
    unsigned char pad1f4[8];
    int ex;
    int ey;
    void f51ab90();
};
