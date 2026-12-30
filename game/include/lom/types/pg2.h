#pragma once

struct Pg2 {
    unsigned char *buf;
    int field004;
    int field008;
    unsigned field00c;
    unsigned short *pal;
    unsigned char fl;
    unsigned char pad015[11];
    int f47efd0(int, int, int);
    void f4946d0(int, int, int, int, int);
    void f497270(int, int, int, int, unsigned short);
};

struct E1Menu {
    unsigned char pad000[60];
    Font *font;
    unsigned char pad040[16];
    Pg2 pl;
    unsigned char pad070[56];
    unsigned char pt[8];
    unsigned char pad0b0[28];
    int field0cc;
    int field0d0;
    int field0d4;
    int field0d8;
    int field0dc;
    int field0e0;
    int field0e4;
    unsigned char pad0e8[1432];
    void *field680;
    G6Dds *field684;
    void *field688;
    unsigned char pad68c[141436];
    E1RlM rl[4];
    unsigned char pad22f98[92];
    int field22ff4;
    unsigned char pad22ff8[173492];
    int field4d5ac;
    unsigned char pad4d5b0[28];
    int field4d5cc;
    int field4d5d0;
    void f4779b0(int, int, int, int, int);
};

struct Surf {
    unsigned short *bits;
    int field004;
    char lom_gap_0[4]; int mode;
    char lom_gap_1[4]; int pitch;
    char lom_gap_2[4]; int field010;
    char lom_gap_3[4]; int flags;
    G6Dds *field018;
    char *z1c;
    void m438950(void *, int, int);   
    void m43aaa0(void *, int, int, unsigned char);   
    void f47fd20();
    void surface_clear_fields();
    void surface_set_sub_rect(Surf *, void *);
    Surf * f4950c0(lom_iptr);
    Surf * f4950f0(lom_iptr, int);
    void surface_free();
    void f495db0(void *, int, int);
    void f495f90(void *, int, int, int, int);
    void f4960f0(void *, int, int, int, int);
    void f496250(void *, int, int, int, int);
};

struct E1Pl : Surf {
    void f43abd0(void *, void *, int, int, int, int);
};

struct E1Rg {
    void display_blit_dirty_rects(Blit *);
};

struct E2Dg {
    char * f4c9920();
};
