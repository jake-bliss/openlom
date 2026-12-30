#pragma once

struct D1BItem {
    short id;
    short w;
    char kind;
    char sub;
    int f434100();
};

struct D1Barter {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    int f14;
    int f18;
    char f1c;
    char f1d;
    char f1e;
    char f1f;
    int f20;
    int f24;
    Item_2 it[14];
    int f433690(int side, int what);
};

struct D2Bq {
    unsigned char base_W4c1Sm[748];
    unsigned char pad2ec[276];
    D2Un2 *f52be20();
    void __fastcall f52de40();
    void f52dfa0(int *ids, int n);
    void f52c730(int on);
};

struct D2Cb8 {
    void f429110(int a, int b);
};

struct D2Cc {
    unsigned char base_G12Z6[28];
    unsigned char pad1c[716];
    int f2e8;
    unsigned char pad2ec[36];
    unsigned char cur[236];
    unsigned stamp;
    char *sel_find_current_army();
    int f52c0c0(int p1, int p2, int p3, int p4, int p5);
    int f52e830(int x, int y, int flag);
    int f52e8f0(int x, int y, int flag);
    void f52c010(void *n);
    int f530250();
};

struct D2Qe {
    unsigned char base_Entity[76];
    int f4517e0();
    Map *get_map();
};

struct __attribute__((aligned(8))) D2Rj {
    unsigned char pad0[36];
    char lom_gap_0[36]; unsigned f24;
    char lom_gap_1[4]; unsigned f28;
    char lom_gap_2[4]; unsigned char pad2c[916];
    char lom_gap_3[56]; int f3c0;
    unsigned char pad3c4[16];
    int f3d4;
    void f521cd0(void *m);
};

struct __attribute__((aligned(8))) D2Rl {
    unsigned char pad0[44];
    char lom_gap_0[44]; unsigned f2c;
    char lom_gap_1[4]; int f30;
    unsigned f523350(int param);
};

struct D2Zk {
    unsigned char base_W4c1Sm[748];
    unsigned char pad2ec[4];
    int f2f0;
    void f52ff40(S12Tsp *u);
};

struct __attribute__((aligned(8))) D4Army {
    unsigned char pad0[4];
    char lom_gap_0[4]; int f4;
    char lom_gap_1[4]; unsigned char pad8[20];
    char lom_gap_2[20]; int loc1c;
    char lom_gap_3[4]; unsigned char pad20[12];
    char lom_gap_4[12]; void * spr;
    unsigned char pad30[24];
    char lom_gap_5[24]; int f48;
    char lom_gap_6[4]; int f4c;
    char lom_gap_7[4]; unsigned char pad50[112];
    char lom_gap_8[104]; char c0;
    unsigned char padc1[3];
    char lom_gap_9[4]; unsigned char slots[1140];
    char lom_gap_10[660]; unsigned char pad538[36];
    char lom_gap_11[4]; unsigned char a[12];
    char lom_gap_12[12]; unsigned char b[36];
    char lom_gap_13[36]; void * p58c;
    unsigned char pad590[8];
    void * p598;
    unsigned char pad59c[64];
    void f4e74d0(int from, int to);
char lom_gap_14[8]; };

struct D4Bx {
    int a0;
    int a4;
    int a8;
    int ac;
    int a10;
    int a14;
    int a18;
    int a1c;
    int a20;
    int a24;
    int a28;
    int a2c;
    int a30;
    int a34;
    int a38;
    int a3c;
    int a40;
    int a44;
    int a48;
    void f4ecc90();
    void f4eccc0(lom_iptr p1, lom_iptr p2, int p3, lom_iptr p4, int p5, lom_iptr p6, int p7, lom_iptr p8);
};

struct D5Pl {
    unsigned char pad0[52];
    char b34[1];
    unsigned char pad35[5491];
    int id;
    unsigned char pad15ac[44];
    unsigned fl;
    int f15dc;
    unsigned char pad15e0[1956];
    void f4bcb40(BarterSlots *s);
    void player_inc_contact_count(int v);
    int player_get_contact_count(int o);
};

struct D5Z {
    unsigned sel_get_current_unit_mask();
};

struct Def {
    unsigned w[18];
    int f42dcf0();
    int f42dd70();
    int f42ddf0();
    int f42de70();
    Def();
    static void *operator new[](__SIZE_TYPE__ n);
    static void operator delete[](void *p);
};

struct E1Fb {
    int id0;
    int id1;
    int i2;
    int i3;
    unsigned char pad10[24];
    unsigned char ev[84];
    int f4317f0(void * unused, char *obj, int id);
};

struct __attribute__((aligned(8))) E1Sl {
    unsigned char pad0[76];
    int f5221f0(int a, int b);
char lom_gap_0[44]; };

struct E2Cl {
    int f4808e0(int *q);
};

struct E2Cx {
    int a0;
    int a4;
    int f8;
    int ac;
    int barter_side_market_value(int p, int w);
    int f435010(int p, int target);
};

struct __attribute__((aligned(8))) E3Army {
    unsigned char pad000[620];
    int f26c;
    int f270;
    char lom_gap_0[4]; void * accel;
    unsigned char pad278[5764];
    int f18fc;
    unsigned char pad1900[4];
    int f1904;
    unsigned char pad1908[980];
    int f1cdc;
    unsigned char pad1ce0[135660];
    int f22ecc;
    unsigned char pad22ed0[980];
    int f232a4;
    unsigned char pad232a8[8304];
    int cur;
    unsigned char pad2531c[56];
    int f25354;
    unsigned char pad25358[728];
    int depth;
    int f25634;
    unsigned char pad25638[432];
    void f4ffa80();
    void f4ffc90();
};

struct __attribute__((aligned(8))) E3Blk {
    int w[15];
    int f4f2470();
    int f4f2790(int a, int b, int c);
char lom_gap_0[60]; };

struct E3Ord {
    int d[3];
    int f0c;
    int f10;
    int f14;
    int f18;
    int p1c[2];
    int a24;
    int a28;
    unsigned char pad2c[12];
    int a38;
    int f4f20e0();
    int f4f1df0();
};
