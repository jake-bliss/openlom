#pragma once

struct G8Arr;
struct G8Cs;
struct G8Cx;
struct G8Ev;

struct G8Q4 {
    int a, b, c, d;
};

struct G8Rs {
    char * f505110(int a, int b);
};

struct G8Arr {
    lom_iptr *data;
    int cnt;
    int cap;
    G8Arr *sprite_ref_palette_array_ctor();
    void f4b9d50();
    int sprite_ref_palette_array_alloc(int n);
    void sprite_ref_palette_array_free();
    lom_iptr sprite_ref_palette_get(int i);
    int sprite_ref_palette_add(const char *name);
};

struct G8Ev {
    void f4ba870();
    void f4ba8d0(lom_iptr a);
    void f4ba910(lom_iptr a);
    void f4ba940();
    G8Ev *f4ba850();
};

struct G8Cs {
    void ai_plan_attack_analyze_path(int *p);
    G8Cs *ai_plan_attack_ctor();
    void ai_plan_attack_dtor();
    void ai_plan_attack_reset();
};

struct __attribute__((aligned(8))) G8Pr {
    int a; char lom_gap_0[4]; int  b;
};

struct G8Vd {
    virtual void v0(int a);
};

struct G8Q10 {
    void f462d70(int a);
};

struct G8Cx {
    int a0, a4, a8, ac;
    int barter_side_market_value(int a, int b);
};

struct __attribute__((aligned(8))) G8Cm {
    int a0; char lom_gap_0[4]; int  a4; char lom_gap_1[4]; int  a8; int  ac; int  a10; int  a14; int  a18; int  a1c; int  a20; int  a24; int  a28;
    int f4bf800(int *out, int k);
    void f4bf760(int p);
    void f4bf4c0(int p, G8Cx *x);
    int diplomacy_data_get(int k, int *o);
};

struct G8Is {
    char *p;
    int f4c3980();
    int f52c720(int a);
};

struct G8Sv {
    int f0, f4, f8, fc, f10, f14, f18, f1c, f20;
    char rest[0xec - 0x24];
};
