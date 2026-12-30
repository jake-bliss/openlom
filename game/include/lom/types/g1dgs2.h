#pragma once

struct __attribute__((aligned(8))) G1DGs2 {
    unsigned char base_GameState[143564];
    int f4291a0(S12Tsp *a, int ai, S12Tsp *b, int bi, int key);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G1DGs3 {
    unsigned char base_GameState[143564];
    int f429150(int a, int ai, int b, int bi, int key);
    int f429380(int a, int ai, int b, int bi, int key);
char lom_gap_0[25380]; };

struct G1DObj18 {
    void f427b50();
};

struct G1DObj80 {
    void f427b90();
};

struct G1DPair {
    int a;
    int b;
};

struct G1DPair3 {
    int a;
    int b;
};

struct G1DPair2 {
    int f42f120(GameScript *vm, int *src, void *o);
};

struct __attribute__((aligned(8))) G1DS11 {
    unsigned char pad0[28];
    char lom_gap_0[20]; Item * head;
    Item *f428bf0(int key);
};

struct G1DS15 {
    void f428f00(void *p, int i);
};

struct G1DS16 {
    void f428f20(void *p, int i);
};

struct G1DS17 {
    int f428f40(void *p, int i);
};

struct __attribute__((aligned(8))) G1DS2 {
    unsigned char pad0[28];
    char lom_gap_0[4]; Item * head;
    unsigned char pad20[44];
    void f4286d0(int a, int b);
};

struct __attribute__((aligned(8))) G1DS20 {
    unsigned char pad0[28];
    char lom_gap_0[20]; Item * head;
    Item *f42aec0(int id);
};

struct __attribute__((aligned(8))) G1DS3 {
    unsigned char pad0[28];
    char lom_gap_0[20]; Item * head;
    void f428720(int a, int b);
};

struct __attribute__((aligned(8))) G1DS5 {
    unsigned char pad0[141916];
    char lom_gap_0[4]; unsigned char recs[480];
    char lom_gap_1[160]; int count;
    int f4288e0(void *r);
};

struct __attribute__((aligned(8))) G2dArmyF14 {
    unsigned char pad0[20];
    char lom_gap_0[20]; int f14;
    int f44bdb0(int n);
};

struct __attribute__((aligned(8))) G2dArmyList {
    int f0;
    char lom_gap_0[4]; unsigned char pad4[84];
    int a58[168];
    int a2f8[30];
    int a370[120];
    int a550[240];
    int a910[192];
    unsigned char padc10[192];
    int pcd0;
    G2dArmyList *f44c4b0();
};

struct G2dCnt {
    int x;
    G2dCnt();
    ~G2dCnt();
};

struct G2dGuard {
    unsigned char a;
};

struct __attribute__((aligned(8))) G2dModSrc {
    int d[9];
    char lom_gap_0[4]; void * next;
    int f452fc0(void *c);
    G2dModSrc();
    ~G2dModSrc();
};

struct G2dStub {
    int f44b450(int);
};

struct G2dStub2 {
    int f44b470(int, int);
};

struct G2dStub3 {
    int f44b480(int);
};

struct __attribute__((aligned(8))) G2dVArmy {
    void * obj;
    unsigned char pad4[52];
    int f38;
    int f3c;
    int f40;
    int f44;
    int f48;
    int unit_count;
    int f50;
    int f54;
    char a58[672];
    unsigned char pad2f8[120];
    int f44c510(const char *name);
};

struct __attribute__((aligned(8))) G2dVArmyD {
    void * obj;
    unsigned char pad4[68];
    int f48;
    int unit_count;
    int f50;
    int f54;
    char a58[672];
    void f44c7d0(int n);
};

struct __attribute__((aligned(8))) G2dVArmyL {
    void * obj;
    unsigned char pad4[52];
    int f38;
    int f3c;
    int f40;
    int f44;
    int f48;
    int unit_count;
    int f50;
    int f54;
    char a58[672];
    unsigned char pad2f8[120];
    int f44c630(const char *name);
};

struct G2dW {
    int d[2];
    int f453320(void * a, int b);
    int f453340(void * a, int b);
};

struct __attribute__((aligned(8))) G2rObj {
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
    unsigned char pad4[36];
    int f28;
    unsigned char pad02c[42];
    short f56;
    void f447360(int a);
};

struct G2rRecArr {
    int cap;
    int n;
    void * a;
    int f454780(void *r);
};

struct G2rRecTab {
    int f0;
    int n;
    void * a;
    int f4547d0(int id);
};

struct __attribute__((aligned(8))) G2rSl {
    unsigned char pad0[52];
    char lom_gap_0[52]; char f34;
    char f35;
    char f36;
    int f4551a0(int i);
};

struct G2rSl_2 {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    void f455210(int a, int b, int c, int d, int e);
};

struct G2rSl_3 {
    unsigned char pad0[20];
    int f14;
    int f18;
    int f1c;
    void f455270(int a, int b, int c);
};

struct __attribute__((aligned(8))) G2rU {
    unsigned char pad000[72];
    char lom_gap_0[72]; int f48;
    char lom_gap_1[4]; unsigned char pad04c[10];
    char lom_gap_2[8]; short mode;
    unsigned f449a20(int a);
    int f4498d0(void * a);
};

struct __attribute__((aligned(8))) G3AHolder {
    unsigned char pad0[24];
    char lom_gap_0[24]; int a;
    char lom_gap_1[4]; int b;
    void f4554c0();
};

struct G3AUnit {
    unsigned char pad0[960];
    int a3c0[5];
    int a3d4[5];
    void f523160();
};

struct G3DB {
    void path_job_queues_drain();
};

struct G3DC {
    int f42e5a0(GameScript *vm, int p2);
};

struct __attribute__((aligned(8))) G3FEnt {
    unsigned char base_Entity[76];
    int f4225a0(EntR *site, int quiet);
char lom_gap_0[76]; };

struct __attribute__((aligned(8))) G3GWorld {
    unsigned char pad0[142396];
    char lom_gap_0[25324]; int f22c3c;
    int f22c40;
    void f461ec0();
};

struct G3MSub3b24 {
    int f42f4d0(GameScript *vm, int a, int b);
};

struct __attribute__((aligned(8))) G3QUnit {
    unsigned char pad0[28];
    char lom_gap_0[28]; Item * head;
    unsigned char pad20[8];
    char lom_gap_1[8]; int f28;
    char lom_gap_2[4]; unsigned char pad2c[152];
    char lom_gap_3[144]; int fc4;
    Item *f428c10();
    Item *f428c40();
    void f4675b0(unsigned a, lom_svpay b, GameScript *vm);
};
