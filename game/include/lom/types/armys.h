#pragma once

struct __attribute__((aligned(8))) ArmyS {
    unsigned char base_Entity[76];
    char lom_gap_0[76]; int unit_count;
    char lom_gap_1[4]; int cur;
    char lom_gap_2[4]; unsigned char pad54[112];
    char lom_gap_3[104]; unsigned char slots[1140];
    int army_unit_can_transfer_artifacts(int i);
char lom_gap_4[660]; };

struct __attribute__((aligned(8))) ArmySl {
    unsigned char base_Entity[76];
    char lom_gap_0[76]; int unit_count;
    char lom_gap_1[4]; int cur;
    char lom_gap_2[4]; unsigned char pad54[112];
    char lom_gap_3[104]; unsigned char slots[1140];
    void f420470();
char lom_gap_4[660]; };

struct ArmyT {
    unsigned char base_Entity[76];
    int unit_count;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    unsigned char pad538[120];
    int f5b0;
    int f5b4;
    int f5b8;
    int f5bc;
    int f5c0;
    int f5c4;
    unsigned char f5c8;
    unsigned char pad5c9[3];
    int f5cc;
    unsigned char pad5d0[12];
    int f414e50(unsigned mask, int *out);
};

struct ArmyV {
    ~ArmyV(); virtual void scalar_dtor_slot(unsigned);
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
    unsigned char pad4[24];
    int f1c;
    unsigned char pad20[8];
    int f28;
    unsigned char pad2c[4];
    unsigned f30;
    unsigned char pad34[16];
    int f44;
    int f48;
    int unit_count;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    unsigned char pad538[164];
    void f415c20(void *p, int own);
    ArmyV(int);
    static void *operator new(__SIZE_TYPE__ n);
};

struct Army_5781d0 {
};

struct Army_578f60 {
};

struct Army_578f68 {
};

struct Army_5a8078 {
    int v;
    unsigned char pad4[1020];
};

struct Army_5aeea0 {
};

struct __attribute__((aligned(8))) Arr {
    void * p;
    int n;
    Arr *f41fa20();
};

struct Arr2 {
    int n;
    int f41fa50(int cnt);
};

struct __attribute__((aligned(8))) Arr3 {
    void * p;
    int n;
    void f41fac0();
};

struct ArtReg {
    lom_iptr art_type_table_get(int type);
};

struct ArtTab {
    int cnt;
    int cap;
    Rec80 * arr;
    int art_type_table_alloc(int n);
    int art_type_table_add(Rec80 *src);
    void art_type_table_enum(GameScript *vm, unsigned tag, lom_svpay payload);
    ~ArtTab();
};

struct __attribute__((aligned(8))) Aura {
    int w0;
    int w4;
    int w8;
    int wc;
    ItY * o10;
    ItY * o14;
    ItY * o18;
    ItY * o1c;
    unsigned w20;
    unsigned char pad24[7520];
    void fx_set_init(int a, int b, int c);
    void fx_set_set_action(int a);
    void fx_set_stop_sound();
};

struct __attribute__((aligned(8))) B10bDep {
    unsigned char base_Entity[76];
    char lom_gap_0[76]; int cnt;
    char lom_gap_1[4]; int cur;
    char lom_gap_2[4]; unsigned char pad54[112];
    char lom_gap_3[104]; unsigned char slots[1140];
    void army_layout_unit_groups();
    void army_unit_index_to_group_position(int, int *, int *, int);
    void turn(int *a, int *b);  
    int f4e7250(int a);
    int army_layout_selection_groups();
    int army_group_position_to_unit_index(int a, int b);
    Map *map();
char lom_gap_4[660]; };

struct B10bEo {
    int f4c1d30();
};

struct B10bG45 {
    unsigned char base_Entity[76];
    void zero64();  
    void f45a260(int i, int x, int y, int z, int *o1, int *o2);
};

struct B10bHd {
    void * spr;
    int p04;
    int p08;
    int w;
    int h;
};

struct __attribute__((aligned(8))) B10bLoB {
    short * recs;
    int pad4;
    int pad8;
    int n;
    unsigned char pad010[432];
    void f4c8bb0(int *max_a, int *max_b);
};

struct B10bMa {
    void * f0;
    void * f4;
    void * f8;
    void f4b09d0(int *p, int *q);
    void f4b0560(int a, int b, int c, int d);
    void f4b05b0(int a, int b, int c, int d);
};

struct B10bObj {
    unsigned char pad0[20];
    int f14;
    void set_f14(int v);  
};

struct B10bSq {
    int id;
    void f5260a0(void *p);
    void f5260e0(void *p);
};
