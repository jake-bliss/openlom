#pragma once

struct G6Bm;
struct G6Dds;
struct G6Fe;
struct G6Hd;
struct G6O1;
struct G6Rr;
struct G6Sb;
struct G6Tb;
struct G6Z;

struct G6Ch {
    int x, y, w8;
    unsigned id;
    char p10[0x2c - 0x10];
};

struct G6Obj {
    void f4903e0();
};

struct G6P8 { unsigned a; int *b; };

struct G6O1 { char pad[8]; unsigned char *flags; };

struct G6O2 { G6O1 *h; char pad[0x118]; char lom_gap_0[16]; int f11c; };

struct G6O3 { unsigned short a; unsigned short w; };

struct G6Z { char pad[0x10]; lom_iptr f10; };

struct G6K4 { G6Z *z; };

struct G6K7 { char pad[0x14]; G6Z **k; };

struct G6Sd {
    int a, id;
    int remap_bounds(int *r, int px, int py);
    unsigned f493f80();
    int remap_draw(void * p1, int p2, int p3, int p4, int p5);
};

struct __attribute__((aligned(8))) G6V7 { char pad[0x1c]; char lom_gap_0[8]; unsigned f1c; };

struct __attribute__((aligned(8))) G6VA { char pad[0x48]; char lom_gap_0[32]; unsigned f48; };

struct __attribute__((aligned(8))) G6VC { char pad[0x22c]; char lom_gap_0[8]; unsigned f22c; };

struct __attribute__((aligned(8))) G6VE { char pad[0x2c]; char lom_gap_0[44]; unsigned char f2c; };

struct G6Ic {
    int a0; lom_iptr a4; int a8, ac; lom_iptr a10;
    G6Ic();
    void f4983a0(lom_iptr a, int b, int c, lom_iptr d);
    void f4983c0(lom_iptr a, int b);
};

struct __attribute__((aligned(8))) G6It {
    char p0[0x28];
    char lom_gap_0[40]; int f28;
    char lom_gap_1[4]; char p2c[0x68 - 0x2c];
    char lom_gap_2[52]; int f68;
};

struct __attribute__((aligned(8))) G6Ev { int a; char lom_gap_0[4]; int  b; };

struct __attribute__((aligned(8))) G6Pe { char p[0x1d84]; char lom_gap_0[828]; };

struct G6Pa {
    char p0[8];
    unsigned char *ent;
};

struct G6Gm {
    char p0[0x680];
    char lom_gap_0[224]; lom_iptr a680;
    char p684[4];
    lom_iptr a688;
    char p68c[0x4d484 - 0x68c];
    int f49aa80();
    void f49aae0();
char lom_gap_1[26992]; };

struct G6Sb {
    unsigned short a0;
    unsigned short m;
    unsigned char *cells;
};

struct G6Rr {
    unsigned short t;
    char p2[9];
    unsigned char n;
    G6Sb *subs;
};

struct G6Tb {
    char p0[0x1a];
    unsigned short cnt;
    G6Rr *recs;
};

struct G6Ob {
    char p0[8];
    G6Tb *tb;
};

struct G6Ls {
    char **v;
    int n, a8;
    G6Ls(char **p);
    G6Ls(char **p, int q);
    int name_list_find(const char *s);
};

struct G6Bm {
    unsigned char fl;
    char p1[3];
    unsigned short w, h;
};

struct G6Hd {
    char p0[8];
    G6Bm *bm;
};

struct G6Ho {
    G6Hd *h;
};

struct G6Fe {
    unsigned short key;
    short x, y;
};

struct G6Fr {
    unsigned short b0 : 8;
    unsigned short n : 8;
    unsigned short w; unsigned short  h;
    unsigned short p6;
    union {
        G6Fe *ents;
        struct {
            short x, y;
        } in;
    };
    G6Dds *sf;
};

struct G6Fx {
    int sz, fx;
    char p8[0x64 - 8];
};
