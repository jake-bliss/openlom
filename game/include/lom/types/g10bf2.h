#pragma once

struct G10Bf2 {
    unsigned char pad000[4];
    int k4;   
    void *k8;   
    int ic;   
    int i10;   

    int f4f57d0(int a1, int a2, void *a3);
    int f4f5840();
};

struct G10Fq2 {
    unsigned char pad000[316552];
    int slot[8];   
    char dir[260];   

    void f504f60();
    void save_trim_temp_log(int a1, int a2);
    void f5050d0();
    char * f505110(int a1, int a2);
};

struct G10Rp {
    unsigned char pad000[143504];
    char lom_gap_0[896]; GameScript *d;   
    unsigned char pad23094[9636];
    char lom_gap_1[852]; union {
        char c;   
        int c4;
    };
    char lom_gap_2[4]; int v;   

    void f4ffed0();
};

struct G11Any {
    unsigned char pad000[294760];
    int w47f68;   
    unsigned char pad47f6c[1440];
    int w4850c;   
    int w48510;   
    unsigned char pad48514[712];

    int f51b9b0();
};

struct G11Gr_3 {
    int w[512];   
    unsigned char pad800[1320];
    unsigned char arr[2176];   
    unsigned char pad15a8[56];
    unsigned char s[1668];   
    unsigned char x[224];   

    void f508090();
};

struct G11Hd {
    int f0;   
    int f4;   
    int f8;   
    int fc;   
    int f10;   
    int f14;   
    unsigned char a[100];   
    char lom_gap_0[4]; unsigned char b[8];   
    char lom_gap_1[8]; G11Nd *list;   

    void f50a1f0();
    void f50a230(void *a1);
    int f50a4b0();
};

struct G11Hd_2 {
    unsigned char pad000[8];
    int f08;   
    int f0c;   
    int f10;   
    unsigned char pad014[112];
    G11En *list;   

    int f50a430(int a1, int a2, int a3, int a4);
    void * f50a570(int a1, int a2);
};

struct G11J {
    unsigned char pad000[224];

    int f4bace0();
    int f51c0f0();
};

struct __attribute__((aligned(8))) G11Ls {
    unsigned char pad000[676];
    char lom_gap_0[44]; char tbl[1];   

    int f5122a0(char *a1);
};

struct __attribute__((aligned(8))) G11Lt {
    unsigned char pad000[676];
    char lom_gap_0[44]; char tbl[1];   

    int f512240(char *a1);
};

struct G11Obj {
    int f4c8660();
};

struct G11Pk2 {
    unsigned char pad000[1704];
    int a;   
    int an;   
    char q[1492];   
    int b;   
    int bn;   
    unsigned char padc8c[15252];
    Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    int selected;   

    void f45cea0(void *a1, void *a2, int a3);
    void f461ec0();
    int f483ba0(int a1);
    void f483be0(void *a1);
    void f484140();
    void f484220();
    int f4849a0(char *a1);
    int f484e10();
    int f485c90(char *a1);
    int f487b10();
    void f4896c0();
    void f48a080(int a1);
    void f4a19c0(int a1, int a2, int a3);
    void net_send_options_packet();
    int f50b9a0();
    int f50b9d0();
};

struct G11Q8 {
    int w[8];   
    unsigned char pad020[4];

    void f50b780(void *a1);
    void * operator_new(unsigned a1);
    void operator_delete(void *a1);
};

struct G11Q8w {
    int w[8];   

    int f50b800(void *a1);
};

struct G11Sb_2 {
    int a0;   
    int w;   
    int h;   
    int pitch;   
    int x10;   
    int flags;   
    G6Dds *z18;   
    char *z1c;   

    int f495370(char *a1);
};

struct G11Ts {
    unsigned char pad000[16];
    char lom_gap_0[8]; char *recs;   
    int n;   

    lom_iptr f508f70(int a1);
};
