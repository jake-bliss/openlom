#pragma once

struct __attribute__((aligned(8))) G1AF0 {
    unsigned char pad0[16];
    char lom_gap_0[16]; char fl;
    int f405a00();
};

struct __attribute__((aligned(8))) G1AGs {
    unsigned char base_GameState[143564];
    int f405440(int *m);
char lom_gap_0[25380]; };

struct G1AGs0 {
    unsigned char base_GameState[143564];
    void f404e60(int id, int loc);
};

struct G1AGs1 {
    void path_request_submit(void *m, int flags);
};

struct G1AGs2 {
    int f47c9e0(int);
};

struct __attribute__((aligned(8))) G1AGs5 {
    unsigned char base_GameState[143564];
    int f4052d0(int id, int cmd, int arg, int loc, char flag);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G1AHx {
    unsigned char base_Entity[76];
    char lom_gap_0[76]; int f4c;
    char lom_gap_1[4]; int cur;
    char lom_gap_2[4]; unsigned char pad54[112];
    char lom_gap_3[104]; unsigned char slots[1140];
    void f404e30(int id, int x, int y);
char lom_gap_4[660]; };

struct __attribute__((aligned(8))) G1AM73 {
    unsigned char base_Map[2108];
    int f4072f0(Entity *a);
char lom_gap_0[532]; };

struct __attribute__((aligned(8))) G1AOrd {
    int cmd;
    char lom_gap_0[4]; int a;
    char lom_gap_1[4]; int b;
    char lom_gap_2[4]; int c;
    char lom_gap_3[4]; unsigned char bits;
    unsigned char pad11[3];
    char lom_gap_4[4]; int d;
    char lom_gap_5[4]; unsigned char pad18[4];
    char lom_gap_6[4]; unsigned char body[60];
    int f4058e0(int *m);
char lom_gap_7[60]; };

struct __attribute__((aligned(8))) G1APath7 {
    char cur;
    char n;
    unsigned char pad2[2];
    char lom_gap_0[4]; int pts[1];
    void f407480(const void *src, int n);
    int f407500(int *out);
};

struct G1AQ0 {
    int f4ee130(int);
};

struct G1AQ6 {
    int f4c2330();
};

struct G1AT63B {
    unsigned char pad0[12];
    int loc;
    char fl;
    unsigned char pad11[3];
    int f405a10(int v);
    int f405a30(int v);
};

struct __attribute__((aligned(8))) G1BPl {
    char b[7556];
    int sum();
char lom_gap_0[828]; };

struct __attribute__((aligned(8))) G1BSlot {
    unsigned char pad0[76];
    unsigned unit_can_cast_breath();
char lom_gap_0[44]; };

struct G1BSlot_2 {
    unsigned char pad0[76];
    unsigned unit_can_spit_web();
};

struct G1BT2 {
    unsigned char pad0[196];
    int f40a970();
};

struct G1BT9 {
    unsigned char pad0[64];
    int f40;
    G1BT9 *f40d2e0();
};

struct G1BT_2 {
    unsigned char pad0[18476];
    int f407860(int a);
};

struct G1BT_3 {
    unsigned char pad0[52];
    int f34;
    unsigned char pad38[8];
    int f40;
    int f409550(int a);
};

struct G1BT_4 {
    unsigned char pad0[108];
    int f6c;
    int f70;
    int f409f70(int a, int dir, int ring, int *ox, int *oy);
};
