#pragma once

struct Add58 {
    int put(const void *s, int unused);  
    int add(void *s);
};

struct __attribute__((aligned(8))) An413 {
    unsigned char base_Entity[76];
    char lom_gap_0[76]; int f4c;
    char lom_gap_1[4]; int cur;
    char lom_gap_2[4]; int f54;
    char lom_gap_3[4]; unsigned char pad058[104];
    char lom_gap_4[96]; char c0;
    unsigned char padc1[3];
    char lom_gap_5[4]; unsigned char slots[1140];
    char lom_gap_6[660]; unsigned char pad538[36];
    char lom_gap_7[4]; unsigned char a[12];
    char lom_gap_8[12]; unsigned char b[36];
    char lom_gap_9[36]; void * p58c;
    unsigned char pad590[8];
    void * p598;
    unsigned char pad59c[64];
    int f413180(int a);
char lom_gap_10[8]; };

struct Ar41f {
    int vt;
    int kind;
    unsigned char pad8[20];
    int v;
    unsigned char pad20[8];
    int f28;
    unsigned char pad2c[4];
    unsigned f30;
    unsigned char pad34[20];
    int f48;
    int f41fda0();
};

struct ArmyC_2 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    int army_teleport_units(unsigned m, int a);
    void army_restore_health(int n, unsigned mask);
    int army_unit_count_castable_spells(int i);
    int army_unit_current_combat_attack_spell(int i);
    int army_unit_current_combat_defend_spell(int i);
    int army_unit_current_terra_spell(int i);
    int army_unit_current_general_spell(int i);
    void army_unit_enum_combat_attack_spells(void *a, unsigned b, int *c, int i);
    void army_unit_enum_combat_defend_spells(void *a, unsigned b, int *c, int i);
    void army_unit_enum_terra_spells(void *a, unsigned b, int *c, int i);
    void army_unit_enum_general_spells(void *a, unsigned b, int *c, int i);
};

struct __attribute__((aligned(8))) ArmyD {
    unsigned char base_Entity[76];
    char lom_gap_0[76]; int f4c;
    char lom_gap_1[4]; int cur;
    char lom_gap_2[4]; unsigned char pad54[112];
    char lom_gap_3[104]; unsigned char slots[1140];
    void dims(int *a, int *b);  
char lom_gap_4[660]; };

struct ArmyF {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    int f538;
    unsigned char pad53c[160];
    int test();  
};

struct __attribute__((aligned(8))) ArmyH {
    unsigned char base_Entity[76];
    char lom_gap_0[76]; int f4c;
    char lom_gap_1[4]; int cur;
    char lom_gap_2[4]; unsigned char pad54[112];
    char lom_gap_3[104]; unsigned char slots[1140];
    void init(Entity *x);  
    void f401730(Entity *a);
    int f4022c0(Entity *a);
    int f4019f0(Entity *, Entity *, int);
    int f407fd0(S12Tsp *a, Entity *tgt, int bias, unsigned dir, int unused, int loc);
    Entity *f401760(Entity *, int, int);
    int f409bc0(Entity *, int);
    int f408a60(Entity *a, Entity *t);
    int f4094d0(Entity *a, Entity *b);
    void f404520(Entity *a);
char lom_gap_4[660]; };

struct ArmyH2 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    void f401570(Entity *a);
};

struct ArmyH3 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    void f401a60(Entity *a);
};

struct ArmyH4 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    void f401d20(Entity *a);
};

struct ArmyH5 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    void f401f50(Entity *a);
};

struct ArmyH6 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    void f402140(int a);
};

struct ArmyH7 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    void f402740(Entity *a);
};

struct ArmyH8 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    void f4028d0(Entity *a);
};

struct ArmyH9 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    void f402a10(Entity *a);
};

struct ArmyH10 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    void f403180(Entity *a);
};

struct ArmyH11 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    void f403380(Entity *a);
};

struct ArmyH12 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    void f403640(Entity *a);
};

struct ArmyH13 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    int f403a90(Entity *a);
};

struct ArmyH14 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    void f403e10(Entity *a);
};

struct ArmyH15 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    void f403eb0(Entity *a);
};

struct ArmyH16 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    int f4042b0(Entity *a);
};

struct ArmyH17 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    void f404370(Entity *a);
};

struct ArmyH18 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    void f404ae0(Entity *t, Entity *u);
};

struct ArmyH19 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    void f404d00(Entity *a);
};

struct ArmyH20 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    int f407a10();
};

struct ArmyH21 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    int f409b90();
};

struct ArmyH22 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    void f40c5b0(void *vm);
};

struct ArmyH23 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    int f54;
    unsigned char pad058[108];
    unsigned char slots[1140];
    int f413500(int a, int b, int c);
};

struct ArmyH25 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    int f4155c0();
};

struct ArmyH27 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    void f41da60();
};

struct ArmyH28 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    int f427fa0(void *fp);
};

struct ArmyH_10 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    void f401fd0(Entity *a);
};

struct ArmyH_11 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    void f40d310(void *vm);
};

struct ArmyH_12 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    void f4fd4d0(void *dc);
};

struct ArmyH_13 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned flags;
    unsigned char pad58[108];
    unsigned char slots[1140];
    unsigned f4207b0(unsigned mask);
};

struct ArmyH_14 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    int f4f5c00(void *r);
};

struct ArmyH_2 {
    unsigned char base_Entity[76];
    int count;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    unsigned char pad538[116];
    signed char f5ac;
    unsigned char pad5ad[3];
    int f415430();
    int f4154a0();
    int f436b50(int);
    int f436bd0(int);
};

struct ArmyH_3 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    int f403880(Entity *a);
    void f403920(Entity *a);
    void f403c30(Entity *a);
    int nearest(int);
};

struct ArmyH_4 {
    virtual void vd(int a);
    unsigned char pad4[72];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    unsigned char pad538[164];
    int f4163a0(void *s);
    int f416450(void *s, int idx);
    ArmyH_4(int owner);
    static void *operator new(__SIZE_TYPE__ n);
    static void operator delete(void *p);
};

struct ArmyH_5 {
    unsigned char base_Entity[76];
    int cnt;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    void *army_find_artifact_in_units(int, int *);
};

struct ArmyH_6 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[36];
    unsigned char b78;
    unsigned char pad79[75];
    unsigned char slots[1140];
    int f421590();
    int f40a9a0();
};

struct ArmyH_7 {
    unsigned char base_EntR[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    int f407d90(int *out);
};

struct ArmyH_8 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    unsigned char pad538[4];
    int f53c;
    int f540;
    unsigned char pad544[72];
    int f58c;
    unsigned char pad590[8];
    int f598;
    unsigned char pad59c[64];
    void f41d220(int d);
    void f41da40(int a);
};

struct ArmyH_9 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    int f4b0860(int *q, int x, int y);
    int f42da60(int *r, int x, int y);
};

struct ArmyI {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    int f54;
    int f58;
    int f5c;
    int f60;
    int f64;
    int f68;
    int f6c;
    unsigned char pad070[4];
    int f74;
    unsigned char f78;
    unsigned char pad079[71];
    unsigned char fc0;
    unsigned char pad0c1[3];
    unsigned char slots[1140];
    int f538;
    int f53c;
    int f540;
    int f544;
    int f548;
    int f54c;
    int f550;
    unsigned char pad554[56];
    int f58c;
    int f590;
    unsigned char pad594[4];
    int f598;
    int f59c;
    int f5a0;
    int f5a4;
    int f5a8;
    unsigned char f5ac;
    unsigned char pad5ad[3];
    int f5b0;
    int f5b4;
    int f5b8;
    int f5bc;
    int f5c0;
    int f5c4;
    unsigned char f5c8;
    unsigned char pad5c9[3];
    int f5cc;
    unsigned char pad5d0[4];
    int f5d4;
    unsigned char pad5d8[4];
    void init();  
};

struct __attribute__((aligned(8))) ArmyK {
    unsigned char base_Entity[76];
    char lom_gap_0[76]; int f4c;
    char lom_gap_1[4]; int cur;
    char lom_gap_2[4]; unsigned char pad54[112];
    char lom_gap_3[104]; unsigned char slots[1140];
    void f41cb60(char *vm, unsigned mask);
char lom_gap_4[660]; };

struct ArmyM {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    int f422fa0(int a, int b);
    int f423320(int a, int b);
    ArmyM *f419cd0(unsigned f);
    int f421610(int a, int b);
    int f4215b0(int a, int b);
    int f414b10(int a);
    void f4217e0(int a);
    int f420420();
    int get_link();  
    int f422df0(int *p);
    int f421670(int *p);
    int f41bdb0();
};

struct __attribute__((aligned(8))) ArmyN {
    unsigned char pad0[28];
    char lom_gap_0[20]; void * head;
    int count(int bit);  
};

struct ArmyObj {
    int map_loc_free_for_terrain_mask(int, int);
};

struct ArmyObj_10 {
    void f428680(int a, int b);
};

struct ArmyObj_11 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    int f421940(int u);
};

struct __attribute__((aligned(8))) ArmyObj_12 {
    unsigned char pad0[28];
    char lom_gap_0[4]; Item * head;
    unsigned char pad20[8];
    int id;
    unsigned char pad2c[32];
    int cnt;
    char q[116];
    char s[1];
    unsigned char padc5[3];
    void f42c1c0(int a, int b);
};

struct __attribute__((aligned(8))) ArmyObj_13 {
    unsigned char pad0[28];
    char lom_gap_0[4]; Item * head;
    unsigned char pad20[8];
    int id;
    unsigned char pad2c[32];
    int cnt;
    char q[116];
    char s[1];
    unsigned char padc5[3];
    void f42c210(int a, int b);
};

struct ArmyObj_14 {
    unsigned char pad0[8];
    int ty;
    int f42d410();
};

struct ArmyObj_15 {
    unsigned char pad0[28];
    unsigned tag;
    int payload;
    short s24;
    short s26;
    int id;
    int v2c;
    unsigned char pad30[32];
    int h;
    int stamp;
    unsigned f43bfa0(int a);
};

struct ArmyObj_16 {
    unsigned char base_Entity[76];
    void f446be0(int *out);
    Entity *pick();
};

struct ArmyObj_17 {
    unsigned char base_Entity[76];
    void f4526a0(GameScript *vm, int tag, lom_svpay pay);
};

struct ArmyObj_18 {
    void f52bd30(int);
};

struct ArmyObj_19 {
    char *barter_item_for_current_player(int a, int b);
};

struct __attribute__((aligned(8))) ArmyObj_2 {
    void * r;
    int p4;
    int p8;
    int n;
    int f4c6600(int idx);
    int f4c6630(int idx);
};

struct ArmyObj_20 {
    void f4a0b70(int a, int b);
};

struct ArmyObj_21 {
    int sel_get_army_and_unit(void **a, int *b);
};

struct ArmyObj_22 {
    int art_unit_can_wield(int owner, int idx);
};

struct ArmyObj_3 {
    int f41ecf0(int id);
};

struct ArmyObj_4 {
    void * head;
    void *f4b9940(void * a, void * b, int c, int *found);
    int f4b9a90(void * a, void * b, int c);
};

struct ArmyObj_5 {
    void f404f90(Entity *, Entity *);
};

struct ArmyObj_6 {
    int f532820(int a, float f2, int b, float f4, float f5);
};

struct ArmyObj_7 {
    unsigned char pad0[7268];
    void f4bb120(void * a);
};

struct ArmyObj_8 {
    int f41d2f0(void *e, int no);
};

struct ArmyObj_9 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    int f41e170(int mask);
};

struct ArmyPair {
    unsigned char a[1500];
    unsigned char b[1500];
    int u[15];
    int v[15];
    int w0;
    int w1;
    int w2;
    int autocalc_count_units_with_fate(int, int, unsigned *);
    int autocalc_set_unit_fate(int, int, int);
    int autocalc_get_unit_fate(int, int, int *);
    ArmyPair();
    ~ArmyPair();
};
