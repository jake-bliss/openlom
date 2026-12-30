#pragma once

struct E2Mp {
    int f4a61e0(int, int);
};

struct E2Ub {
    int * dialog_background_image();
};

struct E2WnA {
    int f48dd30(int, int, int);
};

struct E2WnC {
    int f46c700(int, int, int);
};

struct E2WnD {
    void ui_selection_box_mouse(int, int, int);
};

struct E3Dl {
    virtual int vs0();
    virtual int vs1();
    virtual int vs2();
    virtual int vs3();
    virtual int vs4();
    virtual int vs5();
    virtual int vs6();
    virtual int vs7(int);
    unsigned char pad004[424];
    int k1ac;
    char field1b0[212];
    Surf inner;
    unsigned char pad2a4[131080];
    int f202ac;
    int f202b0;
    int f202b4;
    unsigned char pad202b8[8];
    int f202c0;
    int f202c4;
    unsigned char pad202c8[4];
    void f519980();
    void map_view_alloc_vertex_grid();
    void map_view_get_light_level_range(int *, int *);
    int f51b4e0(int, int);
    void map_view_enum_bad_faces(GameScript *, int, int *);
};

struct __attribute__((aligned(8))) E3Pl {
    char field000[8];
    void f491af0();
char lom_gap_0[8]; };

struct E3S1 {
    void ring_queue_init(int, int);
};

struct E3S2 {
    int unit_type_table_alloc(int);
};

struct E3S5 {
    void f4c98c0();
};

struct E3Sg {
    int field000;
    unsigned char pad004[1020];
    void f530390();
};

struct E3Sl {
    int f0;
    unsigned char pad004[740];
    int m2e8;
    unsigned char pad2ec[276];
    void f52c720(int);
};

struct E3Snd {
    int field000;
    int field004;
    int field008;
    int field00c;
    char name[260];
    void *items;
    void *stk;
    void f4f5440();
};

struct E4Kx {
    unsigned char pad000[304];
    int f130;
    int f134;
    char s138[4];
    unsigned char pad13c[96];
    int f19c;
    unsigned char pad1a0[800];
    char s4c0[32];
    char s4e0[260];
    int w5e4;
    void ui_create_ingame_message_box(int);
    void f4b2d60();
    void f4b2df0();
};

struct FP3 {
    int off;
    int type;
};

struct Fnt {
    void *field000;
    int adv;
    int field008;
    int sp;
    unsigned char field010[7168];
    unsigned char pad1c10[4];
    void f47eb90(int, int, int);
    int font_collect_letters(int, int, char *);
    int font_line_break_length(char *, int);
};

struct Font {
    int field000;
    int field004;
    int off;
    int fc;
    int font_text_width(char *, int);
    void f47f0a0(Surf *, unsigned char *, int, int, int, int, int);
};

struct Font_2 : Font {
    void f47f230(void *, char *, int *, int, int, int);
};

struct G10Bu {
    unsigned char pad000[1668];
    char lom_gap_0[228]; void *field684;
    G6Dds *surf;
    char field68c[141672];
    char lom_gap_1[620]; int on;
    void f504c30();
};

struct __attribute__((aligned(8))) G10Cl {
    unsigned char pad000[143036];
    char lom_gap_0[820]; int field22ebc;
    char lom_gap_1[4]; int field22ec0;
    char lom_gap_2[4]; unsigned char pad22ec4[8];
    int field22ecc;
    int field22ed0;
    void f4fe020();
    void f4fe180();
};

struct G10E4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual int v15();
    virtual int v16(int *);
    unsigned char pad004[74];
    short field04e;
    void *recs;
    char field054[4];
    void *field058;
    void f50cc70();
};

struct G10Fd {
    unsigned char pad000[152344];
    char lom_gap_0[1440]; int cur;
    char lom_gap_1[4]; unsigned char pad2531c[636];
    char lom_gap_2[300]; int field25598;
    unsigned char pad2559c[4];
    char *tab;
    int f4ffdd0();
};
