#pragma once

struct Holder {
    void * p;
    int f4304e0();
    int f4304f0();
};

struct __attribute__((aligned(8))) ItY {
    ~ItY(); virtual void scalar_dtor_slot(unsigned);
    int * tab;
    int cnt;
    unsigned char ac;
    unsigned char padd[259];
    int a110;
    int a114;
    int a118;
    int a11c;
    int a120;
    int f49b450(unsigned char *name, int *p2);
    void imp_free();
    void f49ae00(const char *name, E2Ed *q);
    void f49ab90(int);
    ItY();
    static void *operator new(__SIZE_TYPE__);
    ItY(int a, int b);
};

struct __attribute__((aligned(8))) Item {
    int id;
    int cnt;
    int extra;
    int fc;
    unsigned f10;
    char lom_gap_0[4]; Item * next;
    int art_unit_can_use_spell(int, int, int);
    int f42c300(int a, int b);
};

struct K7C {
    unsigned char base_Entity[76];
    int f440e90();
};

struct __attribute__((aligned(8))) Layers {
    int d[6];
    void *f4b0b80(int a, lom_iptr b, int key);
char lom_gap_0[24]; };

struct __attribute__((aligned(8))) LfA {
    unsigned char pad0[4];
    char lom_gap_0[4]; int f4;
    char lom_gap_1[4]; unsigned char pad8[20];
    char lom_gap_2[20]; int loc1c;
    char lom_gap_3[4]; unsigned char pad20[12];
    char lom_gap_4[12]; void * spr;
    unsigned char pad030[20];
    char lom_gap_5[20]; int f44;
    char lom_gap_6[4]; int f48;
    char lom_gap_7[4]; int f4c;
    char lom_gap_8[4]; unsigned char pad50[112];
    char lom_gap_9[104]; char c0;
    unsigned char padc1[3];
    char lom_gap_10[4]; unsigned char slots[1140];
    char lom_gap_11[660]; unsigned char pad538[36];
    char lom_gap_12[4]; unsigned char a[12];
    char lom_gap_13[12]; unsigned char b[36];
    char lom_gap_14[36]; void * p58c;
    unsigned char pad590[8];
    void * p598;
    unsigned char pad59c[64];
    int f43d520(unsigned mask);
char lom_gap_15[8]; };

struct List {
    unsigned char base_EntityTable[56];
    void *f4fbe60(void *after, int key);
    int f420340(int owner);
    int has_flagged(int owner_);  
    void *f4fbf20(int target, void *cur);
};
