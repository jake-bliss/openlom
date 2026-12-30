#pragma once

struct E4File {
    char p00[0xc];
    unsigned char flag;
};

struct E4Geo {
    char p000[0x22c];
    char lom_gap_0[12]; int f22c; int  f230; int  f234; int  f238; int  f23c; int  f240; int  f244; int  f248; int  f24c; int  f250; int  f254; int  f258; int  f25c; int  f260; int  f264; int  f268; int  f26c;
    char p270[0x202ac - 0x270];
    char lom_gap_1[32]; char **tab;
    char p202b0[0x202c0 - 0x202b0];
    int i0;
    int i1;
    void f511510();
};

struct E4Pal {
    int pal_build_default_light_table();
};

struct E4Rc {
    int a, b, c, d;
};
