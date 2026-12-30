#pragma once

struct G1BNode_2 {
    unsigned char pad000[72];
    G1BNode_2 *f44;   

    void f40bb30();
};

struct __attribute__((aligned(8))) G1BT {
    unsigned char pad000[48];
    char lom_gap_0[48]; unsigned f30;   

    int f407ba0();
    unsigned go();
};

struct G1BT3 {
    int f0;   
    int f4;   
    int f8;   
    int fc;   
    int f10;   

    EntR * f40b3d0();
    EntR * go();
};

struct G1BT4 {
    G1BNode *f0;   
    G1BNode *f4;   

    void f40b3f0();
    void go();
};

struct G1BT5 {
    G1BNode_2 *f0;   
    G1BNode_2 *f4;   

    void f40be50();
    void go();
};

struct G1BT6 {
    unsigned char pad000[56];
    int f38;   

    EntR * f40c580();
    EntR * go();
};

struct G1BT7 {
    int f0;   
    int f4;   
    int f8;   
    int fc;   

    EntR * f40c7a0();
    EntR * go();
};

struct G1BT8 {
    G1BNode2 *f0;   
    G1BNode2 *f4;   

    void f40c7b0();
    void go();
};

struct G1BT_5 {
    unsigned char pad000[68];
    int f44;   

    void f40b0b0();
    EntR * go();
};

struct G1BT_6 {
    unsigned char pad000[72];
    int f48;   

    void f40bb10();
    EntR * go();
};

struct __attribute__((aligned(8))) G2rIds {
    int a[5];   

    void f455320();
char lom_gap_0[20]; };

struct G2rIds2 {
    int a[5];   
    int u;   
    int d1;   
    int d2;   

    void f4553d0();
};

struct G3AMap {
    unsigned char pad000[84];
    char lom_gap_0[68]; void *tab;   
    unsigned char pad058[4];
    char lom_gap_1[4]; int f5c;
    char lom_gap_2[4]; int f60;
    void *cells;   
    unsigned char pad068[4];
    int w;   
    int h;   

    float avg(int a1, int a2);   
    int f457b60(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9);
    int f4a5170(int a1, int a2);
};

struct G3AMapD {
    unsigned char pad000[100];
    void *locs;   
    unsigned char pad068[4];
    int w;   
    int h;   

    void f455e50(int a1, int a2);
    void f455ef0(int a1, int a2);
    int f455f70(int a1, int a2, int a3);
    void go(int a1, int a2);
};

struct G3CIntRd {
    int pad;   
    int v;   

    void f462fd0(void *a1);
    int rd(void *a1);
};

struct G3CIntWr {
    int pad;   
    int v;   

    void f462ff0(void *a1);
    int wr(void *a1);
};

struct __attribute__((aligned(8))) G3CMapRows {
    unsigned char pad000[100];
    char lom_gap_0[84]; int f64;
    char lom_gap_1[4]; unsigned char pad068[4];
    int lw;   
    int lh;   

    int f4562f0(int a1, int a2);
    int rows(int a1, int a2, int a3);   
};

struct G3DBg2 {
    unsigned char pad000[18464];
    Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    int selected;   

    int f45cf70(void * a1);
    int f45d2e0(int a1, int a2, lom_iptr a3, int a4, int a5, void * a6, void * a7, void * a8, void * a9);
    void f481f40();
    int go(int *a1);
};

struct G3DV64 {
    int pad[24];   
    Blk blk;   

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
    virtual void upd();
    int load();   
};

struct G3FLtB {
    unsigned char pad004[76];
    float f50;
    unsigned char pad054[208];
    float f124;
    float f128;
    unsigned char pad12c[8];
    float f134;
    float f138;
    unsigned char pad13c[16];
    int f14c;
    unsigned char pad150[16];
    int f160;
    unsigned char pad164[142812];
    int f22f40;
    unsigned char pad22f44[68];
    int f22f88;
    unsigned char pad22f8c[260];
    int f23090;
    unsigned char pad23094[528];
    int cur;   
    unsigned char pad232a8[744];
    char dummy;   
    unsigned char pad23591[3];
    unsigned char pad23594[7556];
    int f25318;
    unsigned char pad2531c[21176];
    int f2a5d4;
    unsigned char pad2a5d8[123512];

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
    virtual void upd();
    int rot(float a1);   
    int f5000f0(int a1);
    char * f505110(int a1, int a2);
    int f52cdb0(int a1);
};

struct __attribute__((aligned(8))) G3GGs {
    unsigned char pad000[26176];
    char lom_gap_0[12000]; unsigned f[1889][16];   

    unsigned mask();   
char lom_gap_1[13456]; };

struct G3GMapx {
    unsigned char pad000[100];
    char lom_gap_0[84]; void *locs;   
    int pad;   
    int w;   
    int h;   

    int f4563b0(int a1, int a2, int a3);
    void go(int a1, int a2, int a3);
};

struct G3MSub4d4c {
    void tick_alarm_list_run(GameScript *a1, unsigned a2, int a3);
};

struct G3MapOr {
    unsigned char pad000[100];
    char lom_gap_0[84]; void *locs;   
    char q[4];   
    int lw;   

    int orf(int a1, int a2, int a3);   
};

struct G3Pair40 {
    unsigned char pad000[64];
    int a;   
    int b;   

    void set(int a1, int a2);   
};
