#pragma once
#include "fwd.h"
#include "lp64.h"

 
#pragma pack(push, 1)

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
    int f413500(int, int, int);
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
    int f420970();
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
    NodeC * army_find_champion_with_brain(int *);
    int f413180(int);
    int f414e50(unsigned int, int *);
    int f4192c0();
    int f4225a0(Entity *, int);
    int army_swap_units(int, int);
    void army_teleport(int);
    void army_unit_military_units_remaining(int);
    int army_exit_site();
    int army_split_units_to_player(unsigned int, int);
    int army_turns_to_destination();
    int f426b40(char *);
    int f4c2a10(int);
    Map * map_get();
    int f507200();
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
    Entity * f401810(Entity *, int, int);
    Entity * f402150(Entity *, int);
    void f402200(Entity *, int, int *, int *, int *);
    void f402330(Entity *);
    void f402aa0(Entity *);
    void f402da0(Entity *);
    int f403780(int);
    int f403a90(Entity *);
    void f403c30(Entity *);
    void f404000(Entity *);
    void f4040e0(Entity *);
    void f404410(Entity *);
    void f4045a0(Entity *);
    void f4046f0(Entity *);
    void f404830(void *);
    void f408870(Entity *);
    int f409ca0(Entity *, Entity *);
    int f40a840(Entity *, Entity *, int);
    int f40a8b0(Entity *, Entity *, int);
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
    void f4165d0(Blit *);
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
    int f421700(int *);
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
    int f4155c0();
    int f415770(ArmyH_2 *);
    void f415c20(int *, int);
    int f415e90(int);
    void f4164e0(int, int);
    int f436bb0(int);
    int army_has_prisoners();
    int army_is_prisoner();
    void f4e7ea0();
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
    int f403a90(Entity *);
    void f403c50(Entity *);
    void f403d30(Entity *);
    int f4041e0(Entity *);
    void f4045a0(Entity *);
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
    Item * army_find_artifact_in_units(int, int *);
    void f415b10(ArmyH_5 *, int);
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
    int a(int);
    void f41efa0(int);
};

struct ArmyH_7 {
    unsigned char base_EntR[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    int f407d90(int *out);
    void f407e80();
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
    int c();
    int d_(int, int);
    void e(int);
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
    void f4154e0(int, int);
    int army_swap_units(int, int);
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
    int f43be80();
};

struct ArmyObj_16 {
    unsigned char base_Entity[76];
    int * f446be0(int *);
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
    void *f4b9940(LOM_VPI a, LOM_VPI b, int c, int *found);
    int f4b9a90(LOM_VPI a, LOM_VPI b, int c);
};

struct ArmyObj_5 {
    void f404f90(Entity *, Entity *);
    int f404e60(int, int);
};

struct ArmyObj_6 {
    int f532820(int a, float f2, int b, float f4, float f5);
};

struct ArmyObj_7 {
    unsigned char pad0[7268];
    void f4bb120(LOM_VPI a);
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
    void a(int, int);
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
    void * f42f630(int, int, int, int *, void *, int);
};

struct __attribute__((aligned(8))) ArmyQ {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    int f54;
    int f58;
    int f5c;
    int f60;
    int f64;
    unsigned char blk68[88];
    int fc0;
    unsigned char slots[1140];
    int f538;
    int f53c;
    int f540;
    int f544;
    int f548;
    int f54c;
    int f550;
    int f554;
    int f558;
    unsigned char blk55c[12];
    unsigned char blk568[36];
    char lom_gap_0[4]; void * p58c;
    int f590;
    int f594;
    void * p598;
    int f59c;
    int f5a0;
    int f5a4;
    int f5a8;
    char f5ac;
    unsigned char pad5ad[3];
    int f5b0;
    int f5b4;
    int f5b8;
    int f5bc;
    int f5c0;
    int f5c4;
    char f5c8;
    unsigned char pad5c9[3];
    int f5cc;
    char f5d0;
    unsigned char pad5d1[3];
    int f5d4;
    char f5d8;
    unsigned char pad5d9[3];
    void f411760();
    void f4117f0(unsigned fl);
    ArmyQ *copy(const ArmyQ *s);  
    ArmyQ(ArmyQ *src);
    ~ArmyQ();
    ArmyQ();
    int f4122a0(void *);
    int f412590(void *);
    void f415c20(LOM_VPI, int);
    void f41da60();
    int f420970();
    int f422fa0(int, int);
    int f423320(int, int);
    int f42e5a0(GameScript *, int);
    void f4372e0();
    void f4718b0();
    void path_job_queues_drain();
    void f4a4b00(int);
    void f4bbe50();
    const Entity *cp() { return (const Entity *)this; }
};

struct __attribute__((aligned(8))) ArmyRd {
    unsigned char pad0[4];
    char lom_gap_0[4]; int f4;
    char lom_gap_1[4]; unsigned char pad8[20];
    char lom_gap_2[20]; int loc1c;
    char lom_gap_3[4]; unsigned char pad20[12];
    char lom_gap_4[12]; void * spr;
    int f30;
    char lom_gap_5[4]; unsigned char pad034[20];
    char lom_gap_6[20]; int f48;
    char lom_gap_7[4]; int f4c;
    char lom_gap_8[4]; unsigned char pad50[112];
    char lom_gap_9[104]; char c0;
    unsigned char padc1[3];
    char lom_gap_10[4]; unsigned char slots[1140];
    char lom_gap_11[660]; unsigned char pad538[36];
    char lom_gap_12[4]; unsigned char a[12];
    char lom_gap_13[12]; unsigned char b[36];
    char lom_gap_14[36]; void * p58c;
    unsigned char pad590[8];
    void * p598;
    unsigned char pad59c[64];
    int f4122a0(void *fp);
char lom_gap_15[8]; };

struct __attribute__((aligned(8))) ArmyS {
    unsigned char base_Entity[76];
    char lom_gap_0[76]; int unit_count;
    char lom_gap_1[4]; int cur;
    char lom_gap_2[4]; unsigned char pad54[112];
    char lom_gap_3[104]; unsigned char slots[1140];
    int army_unit_can_transfer_artifacts(int i);
    int army_unit_has_special_effect(int);
    int f427440(int);
char lom_gap_4[660]; };

struct __attribute__((aligned(8))) ArmySl {
    unsigned char base_Entity[76];
    char lom_gap_0[76]; int unit_count;
    char lom_gap_1[4]; int cur;
    char lom_gap_2[4]; unsigned char pad54[112];
    char lom_gap_3[104]; unsigned char slots[1140];
    void f420470();
char lom_gap_4[660]; };

struct ArmyT {
    unsigned char base_Entity[76];
    int unit_count;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    unsigned char pad538[120];
    int f5b0;
    int f5b4;
    int f5b8;
    int f5bc;
    int f5c0;
    int f5c4;
    unsigned char f5c8;
    unsigned char pad5c9[3];
    int f5cc;
    unsigned char pad5d0[12];
    int f414e50(unsigned mask, int *out);
};

struct ArmyV {
    ~ArmyV(); virtual void scalar_dtor_slot(unsigned);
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
    unsigned char pad4[24];
    int f1c;
    unsigned char pad20[8];
    int f28;
    unsigned char pad2c[4];
    unsigned f30;
    unsigned char pad34[16];
    int f44;
    int f48;
    int unit_count;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    unsigned char pad538[164];
    void f415c20(void *p, int own);
    ArmyV(int);
    static void *operator new(__SIZE_TYPE__ n);
    int f415e90(int);
    int f4163a0(SlotR *);
};

struct Army_5781d0 {
    void m();
};

struct Army_578f60 {
    int m(void *, int, void *);
};

struct Army_578f68 {
    void m();
};

struct Army_5a8078 {
    int v;
    unsigned char pad4[1020];
};

struct Army_5aeea0 {
    void m(int, int);
};

struct __attribute__((aligned(8))) Arr {
    void * p;
    int n;
    Arr *f41fa20();
    int a(int);
    void a();
    int f41fa50(int);
};

struct Arr2 {
    int n;
    int f41fa50(int cnt);
};

struct __attribute__((aligned(8))) Arr3 {
    void * p;
    int n;
    void f41fac0() __asm__("__ZN3Arr20formation_table_freeEv");
};

struct ArtReg {
    int art_type_table_get(int type);
};

struct ArtTab {
    int cnt;
    int cap;
    Rec80 * arr;
    int art_type_table_alloc(int n);
    int art_type_table_add(Rec80 *src);
    void art_type_table_enum(GameScript *vm, unsigned tag, lom_svpay payload);
    ~ArtTab();
    void art_type_table_free();
};

struct __attribute__((aligned(8))) Aura {
    int w0;
    int w4;
    int w8;
    int wc;
    ItY * o10;
    ItY * o14;
    ItY * o18;
    ItY * o1c;
    unsigned w20;
    unsigned char pad24[7520];
    void fx_set_init(int a, int b, int c);
    int fx_set_set_action(unsigned int);
    void fx_set_stop_sound();
    void fx_set_free();
    void f42d570(ItY **, int);
    void fx_play_start_sound(int);
    int net_local_computer_id();
};

struct __attribute__((aligned(8))) B10bDep {
    unsigned char base_Entity[76];
    char lom_gap_0[76]; int cnt;
    char lom_gap_1[4]; int cur;
    char lom_gap_2[4]; unsigned char pad54[112];
    char lom_gap_3[104]; unsigned char slots[1140];
    int army_layout_unit_groups();
    int army_unit_index_to_group_position(int, int *, int *, int);
    void turn(int *a, int *b);  
    int f4e7250(int a);
    int army_layout_selection_groups();
    int army_group_position_to_unit_index(int a, int b);
    Map *map();
    int f413180(int);
    int f413500(int, int, int);
    void f413b30();
    void f4141f0(int *, int *);
    void f414430();
    int f4154a0();
    void f415c20(LOM_VPI, int);
    int f436bb0(int);
    int army_unit_group_count();
    int f4e7700();
    void f4e7ea0();
char lom_gap_4[660]; };

struct B10bEo {
    int f4c1d30();
};

struct B10bG45 {
    unsigned char base_Entity[76];
    void zero64();  
    void f45a260(int i, int x, int y, int z, int *o1, int *o2);
};

struct B10bHd {
    void * spr;
    int p04;
    int p08;
    int w;
    int h;
};

struct __attribute__((aligned(8))) B10bLoB {
    short * recs;
    int pad4;
    int pad8;
    int n;
    unsigned char pad010[432];
    void f4c8bb0(int *max_a, int *max_b);
};

struct B10bMa {
    void * f0;
    void * f4;
    void * f8;
    void f4b09d0(int *p, int *q);
    void f4b0560(int a, int b, int c, int d);
    void f4b05b0(int a, int b, int c, int d);
};

struct B10bObj {
    unsigned char pad0[20];
    int f14;
    void set_f14(int v);  
};

struct B10bSq {
    int id;
    void f5260a0(void *p);
    void f5260e0(void *p);
};

struct B406020 {
    int f406020(int);
};

struct B406050 {
    int f406050(int a);
};

struct B406140 {
    int f406140(int a, int b);
};

struct B4061f0_d2 {
    int f4061f0(int a, int b, int c, int d, int e);
};

struct B406460 {
    int f406460(int);
};

struct B407cf0 {
    void f407cf0(int a, int b);
};

struct B4275c0 {
    void f4275c0(int a, int b);
};

struct B43 {
    void f43bf60();
};

struct B4a0c00 {
    int f4a0c00(int a, int b);
};

struct B4be000 {
    int f4be000(int t, int a);
};

struct B4ed0d0 {
    void net_send_add_sprite_unit(int d, int c, int b, int a);
};

struct B507a90_d2 {
    void f507a90(int a, int b, int c, int d, int e);
};

struct Item_2 {
    short n;
    short p2;
    char f4;
    char u;
    void barter_item_get(int *a, int *b, int *c, int *d);
    int f434680(LOM_VPI bt, int a);
    int barter_item_set(char ty, int b, int c, int d);
    int f432bc0();
    void barter_item_revalidate_unit();
    int f434100();
    int f4344a0(Barter *, int, int);
};

struct Barter {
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
    int barter_set_state_propose(int a);
    int barter_set_state_accept(int a);
    int barter_set_state_not_interested(int a);
    int barter_set_state_renegotiate(int a);
    int barter_set_state_cancel_renegotiate(int a);
    int barter_set_state_attack(int a, int b);
    int barter_session_cancel(int a);
    int f4339d0(int unused, int a);
    int barter_side_perceived_value(int a, int b);
    int f435440();
    void barter_enum_artifacts(GameScript *vm, int pid, unsigned tag, lom_svpay payload);
    void barter_enum_units(GameScript *vm, int pid, unsigned tag, lom_svpay payload);
    void barter_enum_items(GameScript *vm, int pid, unsigned tag, lom_svpay payload);
    int barter_add_item(int pid, int packed);
    int barter_item_quantity(int pid, int packed);
    int barter_remove_item(int pid, int packed);
    void barter_enum_spells(GameScript *vm, int pid, unsigned tag, lom_svpay payload);
    void barter_enum_armies(GameScript *vm, int pid, unsigned tag, lom_svpay payload);
    void barter_enum_cities(GameScript *vm, int pid, unsigned tag, lom_svpay payload);
    void barter_enum_buildings(GameScript *vm, int pid, unsigned tag, lom_svpay payload);
    void barter_enum_terrain_sprites(GameScript *vm, int pid, unsigned tag, lom_svpay payload);
    int barter_passive_player();
    int barter_session_start(void *s, void *t);
    void barter_apply_unit_transfers();
    int barter_is_active();
    Item_2 * barter_item_for_current_player(int, int);
    Item_2 * barter_item_slot(int, int, int);
    int barter_side_market_value(int, int);
};

struct BarterSlots {
    int a0;
    int a1;
    int a2;
    int a3;
    int a4;
    int a5;
    int kind;
    int a7;
    int a8;
    int a9;
    int rest[21];
    int barter_is_active();
    void clear();
    int f431310();
    int barter_side_market_value(int, int);
};

struct __attribute__((aligned(8))) Base44c {
    int d[17];
    Base44c *copy(const Base44c *s);  
char lom_gap_0[68]; };

struct __attribute__((aligned(8))) Bits {
    unsigned char * data;
    int size;
    int path_pool_release_path(int *);
    int path_pool_next_step(int *, int);
    void set(int i, unsigned char v);  
    int bit3(int i);  
    void f4279a0(int idx);
    int path_pool_alloc(int);
    Bits();
    ~Bits();
    void a(int *);
    void m(int *, int);
    void m(int *);
    void path_pool_free();
    int path_pool_find_free_run(int);
    int path_pool_store(void *);
    int f427930(int);
};

struct Bits_3 {
    unsigned char * p;
    int low3(int i);  
};

struct __attribute__((aligned(8))) BldB9 {
    unsigned char base_Entity[76];
    void f4485c0();
    void f4473e0();
    void f4476c0();
char lom_gap_0[76]; };

struct BldE {
    unsigned char base_Entity[76];
    int f4c;
    unsigned char pad50[4];
    short s54;
    short s56;
    int f58;
    int f5c;
    unsigned char pad60[4];
    int f64;
    unsigned char pad68[16];
    int f78;
    int f7c;
    int f80;
    int f84;
    int f88;
    unsigned char pad08c[4];
    int f90;
    void f43da60(void *a, int b);
    void f43db60(void *a, int b);
    Entity *f43dbb0();
    Entity *f43dbd0();
    int f43dd80();
    int f43dde0(int k);
    int f43e820(Rec **, int, int, int);
    int f43eff0(int a0, int a1, int a2, int a3, int a4);
    int f445830(Rec **, int, int, int, LOM_VPI);
    Entity *pick();
    void f43dd50();
    int f43de80(int);
    int * f43e680(int *, int);
    char * f43e7b0();
    void f43e910(GameScript *, unsigned int, lom_svpay);
    int f44ede0(int *, int, int, Entity *);
};

struct BldSite {
    void f43e680(int *out, int kind);
};

struct Bldg {
    Bldg *add_579084();  
};

struct __attribute__((aligned(8))) BldgC {
    ~BldgC(); virtual void scalar_dtor_slot(unsigned);
    int f4;
    char lom_gap_0[4]; unsigned char pad8[20];
    char lom_gap_1[20]; int loc1c;
    char lom_gap_2[4]; unsigned char pad20[12];
    char lom_gap_3[12]; void * spr;
    unsigned char pad30[16];
    char lom_gap_4[16]; int f40;
    char lom_gap_5[4]; int f44;
    char lom_gap_6[4]; void * o48;
    int f4c;
    char lom_gap_7[4]; unsigned char pad50[4];
    char lom_gap_8[4]; short s54;
    short s56;
    char lom_gap_9[4]; int f58;
    char lom_gap_10[4]; int f5c;
    char lom_gap_11[4]; unsigned char pad60[4];
    char lom_gap_12[4]; int f64;
    char lom_gap_13[4]; unsigned char pad68[16];
    char lom_gap_14[16]; int f78;
    char lom_gap_15[4]; int f7c;
    char lom_gap_16[4]; int f80;
    char lom_gap_17[4]; unsigned char pad84[12];
    char lom_gap_18[12]; int f90;
    int read(void *fp);  
    void m43bac0(int *p);
    void m43bdc0();
    BldgC();
    BldgC(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
    BldgC &operator=(const BldgC &o);
    void init();
};

struct BldgI {
    void init();  
};

struct BldgJ {
    BldgJ *init();  
};

struct BldgPr {
    unsigned char base_Entity[76];
    unsigned char pad04c[10];
    short f56;
    void promote();  
};

struct __attribute__((aligned(8))) City {
    unsigned char pad0[104];
    char lom_gap_0[72]; int link;
    int get_link();  
};

struct City2 {
    int ret1(int a, int b);  
};

struct __attribute__((aligned(8))) City3 {
    ~City3(); virtual void scalar_dtor_slot(unsigned);
    virtual void vslot11();
    int f4;
    unsigned char pad8[20];
    int loc1c;
    unsigned char pad20[12];
    void * spr;
    unsigned char pad30[20];
    char lom_gap_0[4]; void * o44;
    char name[30];
    char c66;
    char p67;
    int f68;
    int f6c;
    int f70;
    int f74;
    int f78;
    int f7c;
    int f80;
    unsigned char pad84[64];
    unsigned char slots[612];
    unsigned char pad328[24];
    int f340;
    int f344;
    int f348;
    int read(void *fp);  
    City3();
    City3(int a, int b);
    void m4515d0();
    void init();
};

struct __attribute__((aligned(8))) CityQ {
    unsigned char pad0[4];
    char lom_gap_0[4]; int f4;
    char lom_gap_1[4]; unsigned char pad8[20];
    char lom_gap_2[20]; int loc1c;
    char lom_gap_3[4]; unsigned char pad20[12];
    char lom_gap_4[12]; void * spr;
    unsigned char pad30[20];
    char lom_gap_5[20]; void * o44;
    char name[30];
    char c66;
    char p67;
    int f68;
    int f6c;
    int f70;
    int f74;
    int f78;
    int f7c;
    int f80;
    unsigned char pad84[64];
    char lom_gap_6[4]; unsigned char slots[612];
    char lom_gap_7[612]; unsigned char pad328[24];
    char lom_gap_8[16]; int f340;
    int f344;
    int f348;
    int f44ede0(void **out, int a, int c, int pl);
    int city_set_building_level(int, int, int);
    void city_enum_possible_buildings(GameScript *, unsigned int, lom_svpay);
};

struct City_2 {
    unsigned char pad0[108];
    int f6c;
    int get_6c();  
    void clear_6c();  
    int f451bc0();  
};

struct Cls4T {
    int cap;
    int count;
    G3AUnit * base;
    int wc;
    int w10;
    int w14;
    int w18;
    unsigned char pad1c[136];
    float m0[16];
    float m1[16];
    float m2[16];
    float m3[16];
    unsigned char pad1a4[142652];
    int x0;
    int y0;
    int x1;
    int y1;
    int on;
    void *f4efe80(int id);
    int f4b0ee0(int);
    void f43c2e0();
    void f524230();
    void f4af530();
    void mount_types_release_imps();
    void f42e1b0();
    void f4f1890();
    void f50d110();
    void f469bf0();
    void f51a8c0(int a, int b);
    int f524340(int a, int b);
    int alloc(int n);  
    int unit_type_table_add(void *src);
    int f524300(int a, int b);
    int aura_type_table_add(Def *);
    int aura_type_table_alloc(int);
    int get(int, int, int, int);
    char *find(int);
    void clear();
    void * a(int, int, int, int);
    Entity * a(int);
    void * at(int);
    char * f(int);
    int fn(int, int, int, int);
    int g(int, int, int, int);
    void * m(int);
    Def * aura_type_table_get(int);
    void f45a0e0(int, int);
    void f469e80(float);
    void sound_stop_all_channels();
    void sound_release_static_slots();
    void sound_release_idle_dynamic_slots();
    void f48a340();
    void surface_free();
    void f4b0e00();
    void f5000f0(int);
    void f5047e0(const char *, const char *, int);
    void f504ce0(int, int);
    void f508b00();
    int f50d030(int);
    int f50d140(void *);
    void f519980();
    void map_view_alloc_vertex_grid();
    void f51a860(int, int);
    void f51ab90();
    void unit_type_table_free();
    int unit_type_table_alloc(int);
    int f524390(int, int);
};

struct Com {
    unsigned char base_GameState[143564];
    char *f485080(int, int);
    int get(int);  
    int f41f990(int a);
    void f47c8b0();
    void f416400(int);
    void f41e7f0(int);
    void f429150(int, int, int, int, int);
    int f431a60(BarterSlots *);
    void f45d090(void *);
    int f47c610(int *);
    int path_request_submit(int *, unsigned int);
    int path_job_take_result(void *);
    int f480850(void *);
    void f4869d0(int);
    void f489b70(Buf *);
    int f4c1180(int *);
    int f507260(int);
    int f5072f0(int *);
};

struct CombatSlot {
    int f0;
    int f4;
    int f8;
};

struct CurArt {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    void f428f70(GameScript *, int);
};

struct D1BItem {
    short id;
    short w;
    char kind;
    char sub;
    int f434100();
    void barter_item_revalidate_unit();
    int f4344a0(Barter *, int, int);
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
    void selection_clear();
    int sel_add_army(S12Tsp *);
    int sel_get_current_army_id();  
    int sel_get_current_city_id();  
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
    int f52bd80(int, int);
    S12Tsp * f52be20();
    int f52c8a0();
    int sel_get_current_unit_mask();
    void f52ff40(char *);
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
    int f522b60();
    unsigned char * f523260(int);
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
    void f4eccc0(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8);
    D4Bx * f4ecc80();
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
    int player_inc_contact_count(int v);
    int player_get_contact_count(int o);
    int player_is_local();
    void f4bc9c0(void *);
};

struct D5Z {
    unsigned sel_get_current_unit_mask();
};

struct Def {
    LOMX_D_Def
    unsigned w[18];
    int f42dcf0();
    int f42dd70();
    int f42ddf0();
    void f42de70();
    Def();
    int aura_type_load_image(int *, int *, unsigned int, int *, int);
    void aura_type_free_images();
    void aura_type_free_image(int *, unsigned int *);
};

struct E1Fb {
    int id0;
    int id1;
    int i2;
    int i3;
    unsigned char pad10[24];
    unsigned char ev[84];
    int f4317f0(LOM_VPI unused, char *obj, int id);
    void barter_apply_unit_transfers();
    int f431310();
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
    Item_2 * barter_item_slot(int, int, int);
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
    int f4ff050(int, void *, void *, char *);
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
    int f4f1e60();
};

struct __attribute__((aligned(8))) FieldTable {
    void * entries;
    int count;
    int pop_idx(GameScript *vm, int idx, void *base);  
    int push_idx(GameScript *vm, int idx, void *base);  
    FieldTable();
    void f4d61b0(void *);
};

struct __attribute__((aligned(8))) FormTab {
    void * base;
    int count;
    void *f41faf0(int a, int b);
    void m();
};

struct G10E1 {
    int p0;
    int k4;
    unsigned char pad008[32];
    int f28;
    unsigned char pad02c[4];
    int f30;
    unsigned char pad034[20];
    int k48;
    int f4c;
    int f41b6d0();
};

struct __attribute__((aligned(8))) G10K {
    unsigned char pad0[440];
    char lom_gap_0[192]; int k;
    int f502bd0();
};

struct G11Af {
    int pad0;
    int cls;
    unsigned char pad8[40];
    unsigned flags;
    unsigned char pad34[20];
    int owner;
    unsigned char pad4c[1384];
    int f5b4;
    unsigned char pad5b8[20];
    unsigned mask;
    unsigned char f5d0;
    unsigned char pad5d1[3];
    unsigned f506100();
    void f506fb0(int x);
    int army_has_prisoners();
    int f4c2330();
    void f5070a0();
};

struct __attribute__((aligned(8))) SlotQ {
    SlotQ * id;
    int b[2];
    int xp;
    int val;
    void * def;
    G12Eff * effects;
    Item * head;
    int uid;
    unsigned flags;
    int name[9];
    unsigned char pad4c[120];
    int unit_get_attr_total(int, int *);
    int f525fc0();
    void f522000(int *out, int *io);
    UnitRecF *f521e00();
    void *unit_get_figure_group();
    unsigned int unit_is_leader();
    int f428a90();
    unsigned int unit_is_heir();
    void unit_set_special_effect(int a, int b);
    int f528320(int amt);
    B10bObj *f529180();
    int unit_remove_effects(unsigned int, int);
    void f4285d0(int a, int b);
    int f4287c0(int v);
    int unit_get_special_attr(int key, int *out);
    int f5271e0(int key, int *out);
    int f527e60(int k, int v);
    int f527d00(int op, int *arg);
    unsigned f521f10();
    int unit_figure_count();
    int f42c650();
    int f522350(int a, int b, int *out);
    int unit_get_special_effect(int);
    LOM_VPI f5291a0();
    int f5228b0(int a, int b);
    int f522080(void *o, int a, int b);
    LOM_VPI f5291c0();
    int f521eb0();
    int unit_add_effect(G12Eff *);
    int f527fa0(int k, int *o);
    void f5280f0(GameScript *vm, unsigned tag, lom_svpay payload);
    int unit_health_percent();
    int unit_can_polymorph(ArmyH_2 *a, int idx, int uid);
    int f529360(unsigned a, unsigned b, int c);
    int f529480(void *x);
    int f529520(void *x);
    void f529780(void *x, struct GameScript *vm, unsigned p3, int *p4);
    void f529830(void *x, struct GameScript *vm, unsigned p3, int *p4);
    void f529910(void *x, struct GameScript *vm, unsigned p3, int *p4);
    void f5299b0(void *x, struct GameScript *vm, unsigned p3, int *p4);
    int f529600(void *x);
    int f5296a0(void *x);
    void f529400(int v);
    void f529420(int v);
    void f529440(int v);
    void f529460(int v);
    void unit_set_hit_points(int v);
    SlotQ();
    ~SlotQ();
    ;
    void c1(int *);
    char * c2();
    void c3(int);
    char * c4();
    char * c5();
    void * g();
    int f415470();
    Item * f428c10();
    Item * f428c40();
    int f462be0(int, int);
    int f4e7150();
    int f4e8bc0();
    int f521e30();
    int f521e50();
    int f521e70();
    int f521ed0();
    int f521fc0();
    int f5221f0(int, int);
    int f525e80();
    int unit_set_leader_flag(int);
    int unit_set_heir_flag(int);
    int unit_get_sight_radius();
    void unit_slot_release();
    int f5274b0(SlotQ *);
    int f5277e0();
    int unit_permanent_polymorph(int);
    int unit_is_polymorphed();
    int unit_get_original_type();
    void * f529140();
    int unit_slot_init(int, unsigned int);
    void f529e40(unsigned int, int, unsigned int *, int *);
    int f52b110();
    unsigned int unit_can_cast_breath();
    unsigned int unit_can_spit_web();
    int f52b210();
    void f529e40(int);   
};

struct G11Ar_2 {
    unsigned char pad0[40];
    int f28;
    char q[32];
    int n;
    char r[116];
    unsigned char slots[1140];
    int f506010(int mode);
};

struct __attribute__((aligned(8))) G11Av {
    unsigned char pad0[40];
    char lom_gap_0[40]; int f28;
    char lom_gap_1[4]; char q[32];
    char lom_gap_2[32]; int n;
    char lom_gap_3[4]; char r[116];
    char lom_gap_4[108]; unsigned char slots[1140];
    int f5063b0(int mode);
char lom_gap_5[660]; };

struct G11Sb2 {
    int on;
    int pad;
    unsigned char pad8[24];
    int path_job_has_request();
    int path_job_has_result();
    int path_job_submit_request(void *);
    int path_job_pop_request(void *);
};

struct __attribute__((aligned(8))) G11Sc {
    unsigned char pad0[40];
    char lom_gap_0[40]; int w28;
    char lom_gap_1[4]; unsigned char pad2c[32];
    char lom_gap_2[32]; int n;
    char lom_gap_3[4]; unsigned char pad50[116];
    char lom_gap_4[108]; unsigned char arr[608];
    int f522870();
    int f4c1d30();
    int f506010(int);
char lom_gap_5[352]; };

struct __attribute__((aligned(8))) G12Eff {
    int f00;
    int f04;
    int val;
    int id;
    unsigned flags;
    int f14;
    int f18;
    char lom_gap_0[4]; G12Eff * next;
    int unit_effect_merge(G12Eff *list);
};

struct G12Guard {
    unsigned char a;
};

struct __attribute__((aligned(8))) G12St {
    int f0;
    char lom_gap_0[4]; int f4;
    char lom_gap_1[4]; int f8;
    int fc;
    int f10;
    char lom_gap_2[4]; void * f14;
    void * f18;
    NodeT * f1c;
    int f20;
    char lom_gap_3[4]; int f24;
    char lom_gap_4[4]; char z[32];
    char lom_gap_5[8]; int f48;
    void unit_slot_release();
    G12St * unit_slot_ctor();
    void unit_slot_dtor();
};

struct G12UM {
    void * head;
    int polymorph_table_remove(int id);
    int *find(int);
    int polymorph_table_record_unit(SlotQ *);
    int * polymorph_table_find(int);
};

struct __attribute__((aligned(8))) G1AF0 {
    unsigned char pad0[16];
    char lom_gap_0[16]; char fl;
    int f405a00();
};

struct __attribute__((aligned(8))) G1AGs {
    unsigned char base_GameState[143564];
    int f405440(int *m);
    int f40af20(unsigned char *);
char lom_gap_0[25380]; };

struct G1AGs0 {
    unsigned char base_GameState[143564];
    void f404e60(int id, int loc);
};

struct G1AGs1 {
    void path_request_submit(void *m, int flags);
    int m(int);
};

struct G1AGs2 {
    int f47c9e0(int);
    void path_request_submit(void *, int);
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
    int * f4057d0(int *, Entity *, Entity *);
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
    void f4bfd40(int *);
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

struct __attribute__((aligned(8))) G1CGS {
    unsigned char base_GameState[143564];
    Entity *f44c0c0(int, int *);
    int f41d2f0(Entity *, int);
    void f424580(int *);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G1DGs2 {
    unsigned char base_GameState[143564];
    int f4291a0(S12Tsp *a, int ai, S12Tsp *b, int bi, int key);
    void f4288e0(void *);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G1DGs3 {
    unsigned char base_GameState[143564];
    int f429150(int a, int ai, int b, int bi, int key);
    int f429380(int a, int ai, int b, int bi, int key);
    int f4291a0(Entity *, int, Entity *, int, int);
    int f4295d0(int *);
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
    int f428f70(void *, int);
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
    int f453320(LOM_VPI a, int b);
    int f453340(LOM_VPI a, int b);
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
    int f447360(int);
    void m0();
    void m1();
    void m2();
    void m3();
    void m4();
    void m5();
    void m6(int);
    void m7(int);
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
    int f4498d0(LOM_VPI a);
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
    void f522b60();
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
    void f44ea50(int);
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

struct G4CPl {
    int f4bb5a0();
};

struct G4dsQEvt {
    void post(int, int);  
};

struct __attribute__((aligned(8))) G5GsAE {
    unsigned char base_GameState[143564];
    void f4869d0(int v);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G5GsBA {
    unsigned char base_GameState[143564];
    int f417890();
char lom_gap_0[25380]; };

struct G5Obj12 {
    unsigned char base_Entity[76];
    int f4c;
    void f43b930();
    G5Obj12 *f448590(unsigned flags);
    int f43bcd0(int a, int b, int c);
    int f43bda0(int a);
    void f43bdc0();
    void f43bb10(int a);
    int f4418d0();
    int get_link();  
    int vslot19();  
};

struct G5Obj22 {
    void f43ba50();
};

struct G7Guard {
    unsigned char a;
};

struct G7Tri {
    void * a;
    void * b;
    void * c;
    void mount_sprites_free();
    void f4b0250();
};

struct GS6 {
    unsigned char pad0[18476];
    City3 *make_city(int x, int y, int a, int b);  
    int make_bldg(int x, int y, int *p);
};

struct Holder {
    void * p;
    int f4304e0();
    int f4304f0();
    void f430500(int, int, int);
};

struct __attribute__((aligned(8))) ItY {
    ~ItY(); virtual void scalar_dtor_slot(unsigned);
    int * tab;
    int cnt;
    unsigned char ac;
    unsigned char padd[259];
    int a110;
    int a114;
    int a118;
    int a11c;
    int a120;
    int f49b450(unsigned char *name, int *p2);
    void imp_free();
    void f49ae00(const char *name, E2Ed *q);
    void f49ab90(int);
    ItY();
    static void *operator new(__SIZE_TYPE__);
    ItY(int a, int b);
    void imp_reset();
    int imp_load_palette();
    void imp_player_set_imp(int);
    void imp_player_set_sequence(unsigned int);
};

struct __attribute__((aligned(8))) Item {
    int id;
    int cnt;
    int extra;
    int fc;
    unsigned f10;
    char lom_gap_0[4]; Item * next;
    int art_unit_can_use_spell(int, int, int);
    int f42c300(int a, int b);
    void art_node_run_script(int, int, unsigned int, int *);
    int art_unit_can_wield(int, int);
};

struct K7C {
    unsigned char base_Entity[76];
    int f440e90();
    int f451970();
};

struct __attribute__((aligned(8))) Layers {
    int d[6];
    void *f4b0b80(int a, int b, int key);
char lom_gap_0[24]; };

struct __attribute__((aligned(8))) LfA {
    unsigned char pad0[4];
    char lom_gap_0[4]; int f4;
    char lom_gap_1[4]; unsigned char pad8[20];
    char lom_gap_2[20]; int loc1c;
    char lom_gap_3[4]; unsigned char pad20[12];
    char lom_gap_4[12]; void * spr;
    unsigned char pad030[20];
    char lom_gap_5[20]; int f44;
    char lom_gap_6[4]; int f48;
    char lom_gap_7[4]; int f4c;
    char lom_gap_8[4]; unsigned char pad50[112];
    char lom_gap_9[104]; char c0;
    unsigned char padc1[3];
    char lom_gap_10[4]; unsigned char slots[1140];
    char lom_gap_11[660]; unsigned char pad538[36];
    char lom_gap_12[4]; unsigned char a[12];
    char lom_gap_13[12]; unsigned char b[36];
    char lom_gap_14[36]; void * p58c;
    unsigned char pad590[8];
    void * p598;
    unsigned char pad59c[64];
    int f43d520(unsigned mask);
char lom_gap_15[8]; };

struct List {
    unsigned char base_EntityTable[56];
    void *f4fbe60(void *after, int key);
    int f420340(int owner);
    int has_flagged(int owner_);  
    void *f4fbf20(int target, void *cur);
    int f452a50(int);
};

struct MapGuard {
    void fn_47c4b0();
};

struct Msg {
    int f0;
    char type;
    char h5[16];
    int arg;
    int a1;
    unsigned char body[68];
    int blk2[5];
    char tail[147];
    int f48cc40();
    int * m();
};

struct MvPl {
    unsigned char pad0[5592];
    unsigned char f15d8;
    unsigned char pad15d9[1675];
    void f4bb100(LOM_VPI a);
};

struct __attribute__((aligned(8))) NodeA_2 {
    LOMX_D_NodeA_2
    int w[16];
    NodeA_2 * next;
    int idx;
    int f40d3b0(int *fp);
    int f40d4a0(int *fp);
    NodeA_2();
    ~NodeA_2();
    void f40d300();
};

struct NodeC {
    LOMX_D_NodeC
    int f00;
    int f04;
    int f08;
    int f0c;
    int f10;
    int c14;
    int c18;
    int arr[10];
    int cnt;
    int f48;
    int f4c;
    void champion_brain_run(GameScript *, Entity *, int);
    int champion_brain_locate_owner(Entity **out, int *idx);
    NodeC();
    NodeC(const NodeC &o);
    ~NodeC();
    int champion_brain_write(int *);
    int champion_brain_read(int *);
};

struct __attribute__((aligned(8))) NodeT {
    unsigned char pad0[20];
    char lom_gap_0[4]; NodeT * next;
    NodeT();
};

struct __attribute__((aligned(8))) Obj40 {
    LOMX_D_Obj40
    ~Obj40(); virtual void scalar_dtor_slot(unsigned);
    char b[60];
    void imp_player_set_imp(void *item);
    Obj40(void *item);
    static void *operator new(__SIZE_TYPE__ n);
    Obj40();
    void f49dc60(int, int);
char lom_gap_0[60]; };

struct Obj579008 {
    void fn_43be40();
};

struct OgVU {
    int f4164e0(int idx, int flag);
};

struct OhdUN {
    unsigned char base_EntR[76];
    int f4c;
    int f50;
    int f54;
    int f58;
    int f5c;
    int f60;
    int f64;
    unsigned char pad068[88];
    int fc0;
    unsigned char pad0c4[1140];
    int f538;
    int f53c;
    int f540;
    int f544;
    int f548;
    int f54c;
    int f550;
    int f554;
    int f558;
    unsigned char pad55c[48];
    int f58c;
    int f590;
    int f594;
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
    unsigned char f5d0;
    unsigned char pad5d1[3];
    int f5d4;
    unsigned char f5d8;
    unsigned char pad5d9[3];
    void f415170(EntR *d, unsigned mask);
};

struct P7Obj {
    S12Sub2 * a;
    S12Sub2 * b;
    S12Sub2 * c;
    void f4b0400(int id);
    void mount_sprites_set_action(unsigned int);
    void mount_sprites_set_facing(int);
    int f4b0960(int);
    void f4b0520(int a, int b);
    void s(void **, int);
    void z();
    int mount_sprites_any();
};

struct PlQ {
    unsigned char pad0[5544];
    int f15a8;
    void f4bfd70(int *amt);
};

struct __attribute__((aligned(8))) PlX {
    char b[7556];
    void f4bb140(void *);
    void f4bb120(void *);
char lom_gap_0[828]; };

struct Pth {
    char cur;
    char lim;
    short pad;
    unsigned char items[8];
    int next(void *out);  
};

struct Q7Obj {
    int f42dbb0(int u);
    void c();
};

struct Rec1k {
    int state;
    int f4;
    int f8;
    float fc;
    unsigned char pad10[728];
    int f2e8;
    unsigned char pad2ec[276];
    void f52bb10(int, int);
};

struct Rec400 {
    int state;
    unsigned char pad4[1020];
    int f52d160();
    void selection_clear();
    int sel_get_current_unit_mask();
    void f52ff40(S12Tsp *);
};

struct Rec58Arr {
    int cap;
    int count;
    void * arr;
    void *get(int i);  
};

struct Rec58bArr {
    int cap;
    int count;
    void * arr;
    int find(int a1, int s, int x, int y);  
};

struct Rec58cArr {
    int cap;
    int count;
    void * arr;
    int add(const void *s);  
};

struct Rec80 {
    LOMX_D_Rec80
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    int f14;
    int f18;
    int f1c;
    int f20;
    unsigned char vals[88];
    int f7c;
    int art_type_current_value();
    Rec80();
    ~Rec80();
};

struct RegB {
    void reg(int *c);
    int m(int, int, void *);
};

struct RmUnit {
    unsigned char base_Entity[76];
    int cnt;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    unsigned char pad538[164];
    void f41dc40();
};

struct S12Sub2 {
    LOMX_D_S12Sub2
    ~S12Sub2(); virtual void scalar_dtor_slot(unsigned);
    int act;
    int p8;
    int cur;
    int a10;
    int a14;
    int a18;
    void * a1c;
    int a20;
    int a24;
    int a28;
    unsigned char a2c;
    unsigned char pad2d[3];
    unsigned char sk[16];
    int imp_player_set_heading(int);
    int f49cb20(int *, int *, int, int);
    int imp_player_set_sequence(int);
    int imp_player_frame_count();
    int imp_player_step_frame();
    unsigned f49cd80(unsigned x, unsigned y, int a, int b, int c);
    void f49cd50(int a, int b);
    void imp_player_reset();
    S12Sub2();
    S12Sub2(void *h);
    static void *operator new(__SIZE_TYPE__ n);
    void a(int);
    void b(int, int, int, int, int);
    void imp_free();
    int imp_seq_is_valid(int);
    void f49c900();
    int imp_player_set_imp(void *);
    void imp_player_create_surface();
    void imp_player_release_surface();
    void * f49cc10(void *, int, int);
    void f49cc80(int *);
    G6Dds * imp_player_get_surface();
    int imp_player_blit(Surf *, int, int, int, int);
    void f49d880();
    int imp_player_direction_count();
    int f49dc60(int, int);
    int f49dcf0(int, int);
    S12Sub2 * imp_player_scalar_dtor(unsigned char);
};

struct __attribute__((aligned(8))) S12Tsp {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int v3(int);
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
    int kind;
    float depth;
    int sx;
    int sy;
    int f14;
    int f18;
    int loc;
    int f20;
    int i24;
    int id;
    S12Sub2 * spr;
    unsigned flags;
    unsigned char fl34;
    unsigned char pad35[3];
    int i38;
    int i3c;
    int i40;
    char lom_gap_0[4]; S12Tsp * link;
    int owner;
    int cnt;
    int cur;
    int eff_move;
    int f58;
    int f5c;
    int f60;
    int f64;
    float radius;
    int f6c;
    int mode;
    int f74;
    unsigned char f78;
    unsigned char pad79[3];
    int f7c;
    unsigned char pad80[20];
    float spin;
    float spin_acc;
    int t;
    int t_max;
    unsigned char a4[12];
    float dx;
    char lom_gap_1[4]; void * dy;
    void * vz;
    float bc;
    char lom_gap_2[4]; void * ay;
    unsigned char slot[76];
    unsigned char pad110[8];
    float o118;
    float o11c;
    float o120;
    unsigned char pad124[32];
    int steps;
    unsigned char pad148[1008];
    int f538;
    int v53c;
    int v540;
    int f544;
    int v548;
    int v54c;
    int v550;
    unsigned char pad554[4];
    int f558;
    unsigned char a[12];
    unsigned char b[36];
    S12Sub2 * spr58c;
    unsigned char pad590[8];
    void * p598;
    float f59c;
    unsigned char pad5a0[8];
    float f5a8;
    char f5ac;
    unsigned char pad5ad[7];
    int f5b4;
    int orig_owner;
    unsigned char pad5bc[12];
    signed char tortured;
    unsigned char pad5c9[3];
    unsigned mask;
    char b5d0;
    unsigned char pad5d1[3];
    int v5d4;
    char f5d8;
    unsigned char pad5d9[3];
    char *f401020(char *a);
    void f401100();
    void f401120();
    void f41dbd0(int a, int b, int c);
    void f41dc10(int a);
    void set_state(int st);  
    void f4193e0(int d);
    int f420620();
    int f4205e0();
    int f420600();
    int f407d50();
    int f458170();
    int f5071c0(int p);
    int f407900();
    Map *map_get();
    int f506110(G11Af *a);
    int f420580();
    void f417800(LOM_VPI);
    int f420560();
    int f405fe0(int a);
    int f421840();
    int f4219a0();
    void f421180();
    int any();  
    int f4119d0(int id);
    int f411a90(int id);
    void f411b50(int a);
    int f4f5a90(int id);
    int f41ebb0(int k);
    int nonnull(void *p);  
    int f4f5b70(int a);
    int f414b80(unsigned mask);
    int f414be0(unsigned mask);
    int f414c40(unsigned mask);
    int f414ca0(unsigned mask);
    void f4166d0(int dx, int dy);
    int is_current();  
    int f420490();
    int f4f68b0(unsigned x, unsigned y, int m, void *pr);
    int slot_flag();  
    int f4192c0();
    void f419360(int d);
    void f419490(int a);
    void f419520(int a);
    int f419590(int a, int b, int c, int *o1, int *o2);
    int f419640(int d, int a1, int a2);
    int f419af0(int a, int b);
    int f419ba0(int id);
    int f4c2a10(int);
    int f506190();
    int f4f6830(int);
    float f41ae30();
    int f41da20();
    int f41e310(int a, int b, int *o1, int *o2);
    int f41e380(int a, LOM_VPI b, LOM_VPI c);
    void f506140();
    int f420480();
    int f41fd40();
    int f4209c0();
    void f5070d0();
    int f468df0();
    void f469070();
    int f47d4b0(int id);
    int f47d570(int id);
    void f47d630(int a);
    int f4f5b30(int a);
    void f47d8a0(int target);
    void step();  
    void f4adce0();
    int f4ba060();
    int f4f6890(int a, int b, int c);
    void f4f5960();
    int f4f5b90(int a);
    int f507200();
    int army_roll_stealth_detect(S12Tsp *o, int x);
    int f50f790();
    int f51bd60(int target, int *out, int cap);
    int show(int sh);
    void m5b70(int);
    Map *map();
    S12Tsp(int);
    static void *operator new(__SIZE_TYPE__ n);
    static void operator delete(void *p);
    void base(int n);
    int land(int ix, int iy);
    int impl(int a, int b, int c, int d);
    S12Tsp();
    void c(int);
    int c();
    int d(int, int);
    void d(int);
    int d();
    void e(int);
    void e();
    int g(int);
    M * g();
    int go(int, int, int);
    void go();
    void * q();
    void s(int);
    void f401160(LOM_VPU);
    void f401730(Entity *);
    Entity * f401760(Entity *, int, int);
    int f4019f0(Entity *, Entity *, int);
    void f407e80();
    int f407fd0(Entity *, Entity *, int, int, int, int);
    int f408a60(Entity *, Entity *);
    int f4094d0(Entity *, Entity *);
    int f409bc0(Entity *, int);
    int f40a9a0();
    void f4117f0(unsigned int);
    void f411ba0(LOM_VPI);
    int f413530(int);
    void f413550();
    int f4141f0(int *, int *);
    int f414d00(char *);
    int f4154a0();
    void f415b10(S12Tsp *, int);
    void f4163a0(void *);
    int f4164e0(int, int);
    int f416a30();
    void f4176d0(int);
    int f419460();
    int f419f30(int);
    int f41a7d0(int);
    void f41ae90();
    void f41b110();
    int f41b670();
    int f41cdf0(int *);
    void f41d220(int);
    void f41da60();
    void f41dc40();
    int f41e420(int);
    int f41ed80(int);
    void f41fda0();
    void f420630();
    int f420890(int);
    int f4208d0(int, int);
    int f420910(int, int);
    int f4209e0(int);
    int f420b80(int, int, int, int, int, int);
    int f421020(int, int);
    void f421590();
    int f421960();
    void f424080();
    void army_exit_site();
    int army_turns_to_destination();
    int f426d20();
    void *f431160(int);
    int f451370(int, int, int);
    void f451500();
    int f468f70();
    void f47d690();
    int f47d900(int);
    int imp_player_set_sequence(int);
    void imp_player_set_heading(int);
    unsigned int f4a4c50(int);
    void f4ae5e0(void *, int, int);
    void f4ba1c0(int);
    int f4ba2b0(int, int, int);
    int army_has_prisoners();
    int army_is_prisoner();
    int f4c2330();
    void army_restore_from_prisoner();
    int f4e72b0(int);
    void army_layout_unit_groups();
    void f4ee130(int);
    void f4f1e60();
    void f4f6760(int *);
    int f4fba60(int, int);
    int f506100();
    int f506340();
    void f506fb0(int);
    void f5070a0();
    int f50c1c0(int, int, int);
    int f50c7f0();
    int f50c980();
    void f51bd40(int, LOM_VPI);
    int f52bf50();
    int f532820();
    S12Tsp * map_get(int, int, int, int, int);   
};

struct __attribute__((aligned(8))) S525 {
    unsigned char pad000[20];
    int f14;
    unsigned char pad018[4];
    char lom_gap_0[4]; Item * head;
    unsigned char pad20[44];
    int f42c680();
    int f525e80();
};

struct Sb {
    void fx_set_free();
    void mount_sprites_free();
};

struct Sb421 {
    void f4087b0(S12Tsp *);
};

struct __attribute__((aligned(8))) Sel_2 {
    unsigned char pad000[64];
    int f40;
    unsigned char pad044[4];
    int owner;
    unsigned char pad4c[4];
    unsigned flags;
    unsigned char pad54[20];
    int loc;
    unsigned char pad6c[160];
    char lom_gap_0[4]; int * recs;
    int nrecs;
    int cap;
    void f437930();
    unsigned int f437680(EntR *);
    int f437760();
    unsigned int f4373e0(SelEnt *, unsigned int *);
    int net_byte_queue_get_msg(int *, int *);
};

struct Self {
    void f403f50(void *e);
    void move(void *, int, int, int, int, int);
    int c51(int, int);
    int c83(int, int);
    void done(void *);
    Rec * get(int, int, int);
    void go(int, int, int, int (*)(unsigned int, int));
    int f43c1c0(int);
    int f43c360(int, int, int, int);
    int f43d230(int);
    int f43d300(int, int, int);
    int f43d360(void *);
    void f43dd50();
    int f43de50();
    int f43de60();
    Entity * f43e7b0();
    int f441350(int, int, int *, int);
    void f441570(int, int, int *);
    void f4416d0(GameScript *, unsigned int, lom_svpay);
    void f441790(GameScript *, unsigned int, lom_svpay);
    void f441830(GameScript *, unsigned int, lom_svpay);
    int f443280();
    int f443eb0(LOM_VPI, int);
    int f443ed0(LOM_VPI, int);
    int * f446be0(int *);
    int * f446d50(int *);
    void f451ba0(int);
};

struct Self2 {
    int f416400(int id);
    int c(Ent *);
};

struct Self4 {
    int f41e250(Msg *);
    void c(int);
    Entity * l(int, int);
};

struct Self6 {
    int f4208d0(int a, int b);
    int c(int);
    void * g();
};

struct Self7 {
    int f420910(int a, int b);
    int d(int, int);
};

struct Self8 {
    unsigned char base_Entity[76];
    int f420970();
    int c(int);
    int d(int, int);
    void * g();
    int n();
};

struct Self13 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    int f421880(int mask);
};

struct Self14 {
    int f4223f0(Msg *);
    Entity * f(int, int);
    Ent * l(int, int);
};

struct Self16 {
    int f427f00(void *fp);
};

struct Self17 {
    void f428630(int a, int b);
};

struct Self18 {
    void f42d8a0(int a, int b, int c);
};

struct Self19 {
    void f42d980(int a, int b, int c);
};

struct Self21 {
    unsigned char base_Entity[76];
    unsigned char pad04c[8];
    short f54;
    short f56;
    int f58;
    int f5c;
    int f60;
    unsigned char pad064[44];
    int f90;
    void f43bac0(void *src);
};

struct Self27 {
    void f43c170();
};

struct Self28 {
    unsigned char base_Entity[76];
    unsigned char pad4c[12];
    int kind;
    unsigned char pad5c[16];
    int f6c;
    unsigned char pad70[16];
    int f80;
    unsigned char pad84[92];
    int fe0;
    int alloc(int n);  
    int f43c360(int a, int b, int c, int d);
    int alloc_43d230(int n);
    void *find(int a, int b, int c);  
    int f43d360(void *e);
    int get_f80();  
    int is_kind13();  
    int f441570(int idx, int b, int *out);
    void f4416d0(void *vm, int a, lom_svpay b);
    void f441790(void *vm, int a, lom_svpay b);
    void f441830(void *vm, int a, lom_svpay b);
    int f443280();
    int f443eb0(LOM_VPI a, int b);
    int f443ed0(LOM_VPI a, int b);
    void f446d50(int *out);
    void set_6c(int v);  
    void clear();
    void *get(int, int, int);
    void *walk();
    Entity *pick();
    int e(int, int, int, int);
    void * f(int, int, int *, int);
    int f(int);
};

struct Self31 {
    void f43d1e0();
};

struct Self32 {
    int f43dcf0(int *p);
    Entity *find(int, int);
    void d(Entity *);
};

struct Self33 {
    void f43dd50();
    int a();
};

struct Self34 {
    void f43e7b0();
};

struct Self35 {
    int f0;
    unsigned char pad004[84];
    int f58;
    int f43f4e0(int a, int b);
};

struct Self36 {
    int f440c80(int *p);
    void *find(int, int);
};

struct Self39 {
    void f448870();
};

struct Self40 {
    void f448a60();
};

struct Self41 {
    void f448c70(int id);
};

struct Self42 {
    unsigned char base_Entity[76];
    void f448e40(int p);
};

struct Self43 {
    void f44ea50(int p);
};

struct Self44 {
    int f44eb60();
};

struct Self45 {
    unsigned char base_Entity[76];
    int f44eba0(int a);
};

struct Self46 {
    int f44eca0(int a, int b);
    int a(int, int);
};

struct Self47 {
    int f44ecc0(int a);
};

struct Self48 {
    int f44ecd0(int *p);
    int a(int, int, int, int);
};

struct Self49 {
    int f44f2a0(int id, void *p2, int p3, int p4, int p5);
    char *find(int, int);
};

struct Self50 {
    unsigned char base_Entity[76];
    __int64 f451970();
};

struct Self51 {
    unsigned char base_Entity[76];
    unsigned char pad04c[124];
    int f452310(int *out);
    void m4fd4b0(int *);
};

struct Self63 {
    unsigned char base_Entity[76];
    void f506ec0();
    int c2(char *, int);
    int c3();
};

struct __attribute__((aligned(8))) Self_2 {
    unsigned char pad0[28];
    char lom_gap_0[4]; Item * head;
    int f20;
    unsigned f24;
    char q[32];
    int f48;
    Item *art_list_create_artifact(int type);
    int art_list_remove_artifact(int key);
    int art_list_can_wield(int *p);
    Item *art_list_find_by_key(int key);
    int art_list_set_wielded(int a, int b, int key, int mode);
    void art_list_push_node(Item *);
    void f428770(int);
    Item * f428bf0(int);
    void * f521e00();
    Cls4T * f529180();
};

struct Self_3 {
    unsigned char base_Entity[76];
    int v4c;
    char q[228];
    int anim;
    char r[344];
    int snd[26];
    unsigned char pad2f8[212];
    int f3cc;
    int h;
    char q_3d4[16];
    int stamp;
    int f522f00();
    int f522f20();
    int f523040();
    unsigned f523530(int arg);
    unsigned f523620(int arg);
    void f521cd0(ItY *);
    int f522b60();
    int f522c90();
    int f522de0();
    void f523160();
};

struct Self_4 {
    void f42d800(int a);
    void f42d9f0(void *o, int a, int b, int c);
    void f42d910(void *o, int a, int b, int c);
    B10bSo * f4bc410();
    B10bSo * f4bc430();
    void d(int, int, int);
};

struct __attribute__((aligned(8))) Self_5 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual int owner();
    virtual int stats(int *out);
    int k4;
    unsigned char pad8[32];
    int v28;
    unsigned char pad02c[24];
    int f44;
    char lom_gap_0[4]; G10E1 * o48;
    int k4c;
    unsigned char pad50[8];
    int v58;
    unsigned char pad5c[40];
    int v84;
    int v88;
    unsigned char pad08c[4];
    int f90;
    void f43be20();
    void f446e90();
    void f43d730();
    int * a(int *);
    void f4ef070();
};

struct Sim {
    char b[1504];
    void f411610();
    void f411910();
    Sim();
    ~Sim();
    void f4117f0(int);
    int f415610(Sim *);
    int f420970();
};

struct __attribute__((aligned(8))) Sink {
    unsigned char base_GameState[143564];
    char lom_gap_0[956]; unsigned char pad230cc[472];
    char lom_gap_1[472]; int f232a4;
    unsigned char pad232a8[9116];
    char lom_gap_2[336]; char f25644[1];
    unsigned char pad25645[20471];
    char lom_gap_3[11656]; int f2a63c;
    unsigned char pad2a640[142684];
    char lom_gap_4[13800]; SNet * f4d39c;
    unsigned char pad4d3a0[152];
    unsigned char f4d438;
    unsigned char pad4d439[3];
    int f489b70(void *m) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
    int f489a30(int *p, int pl);
    int f41c490(int, int, int, int);
    void f41ea40(int);
    void f44f1c0(int, int, int, int, int);
    void f450430(int, int, int, int);
    int f451150(int, int);
    int f4511f0(int, int, int, int, int);
    int f489b50(unsigned int);
    int f48a400();
    void f4c1120(int);
    void f5047d0(const char *);
    void f50d3e0(int, int, int);
};

struct SinkY {
    unsigned char pad0[171659];
    unsigned char pad29e8b[5];
    void f4f6670(int v);
};

struct Slot {
    void unit_load_slot(void *);
    void a(int, int *);
    void b(int *, int *);
    int c(int);
    Obj * d();
    int q(int);
    void s(int, int);
    int f415470();
};

struct Slot2 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    int f415470();
};

struct Slot47 {
    void f5284c0(int *a, int *b, int *c, int *d);
    char * tt();
};

struct __attribute__((aligned(8))) SlotZ {
    unsigned char base_Entity[76];
    char lom_gap_0[76]; int sel;
    unsigned char pad50[884];
    char lom_gap_1[24]; int h;
    int h_3c8;
    unsigned char pad3cc[12];
    int stamp;
    int stamp_3dc;
    int f522c90();
    int f522de0();
    unsigned f523440(int arg);
    void f521cd0(ItY *);
    int f522b60();
    int f523350(int);
};

struct Slot_2 {
    unsigned char pad0[24];
    int ids[30][3];
    int f467840();
    int f4678a0();
};

struct Slot_3 {
    unsigned f524c20(int *f);
};

#include "types/sound_manager.h"

struct Sort {
    void f4ba870();
    void f4ba940();
    void turn_alarm_list_run(GameScript *, int, int);
    void f40f460(GameScript *);
    Sort * f4ba850();
    void f4ba8d0(int);
    void f4ba910(int);
    void f52cef0(int, int);
};

struct __attribute__((aligned(8))) Sp60 {
    unsigned char base_Entity[76];
    char lom_gap_0[76]; int f4c;
    char lom_gap_1[4]; int cur;
    char lom_gap_2[4]; unsigned char pad54[112];
    char lom_gap_3[8]; unsigned char slots[1140];
    int write(void *fp);  
    int read(void *fp);  
    int f4fd4b0(int *);
    Sp60();
    int f412090(void *);
    int f4122a0(void *);
    int f441000(int *);
    int tsprite_load(void *);
    int f50f290(int *);
};

struct Sub {
    int a[5];
    int a_14[3];
    int f20[3];
    unsigned char pad2c[8];
    char f34;
    char f35;
    char f36;
    unsigned char pad37[5];
    int f3c;
    int f40;
    int f44;
    int f48;
    unsigned char facing;
    unsigned char pad4d[3];
    void turn_delta(int dir, int *dx, int *dy);  
    int get(int i);  
    void f455290(int i, int v);
    void f4551f0(char a, char b, char c);
    int get_455640(int i);
    void turn_delta_455750(int dir, int *dx, int *dy);
    void get(int *a, int *b, int *c, int *d, int *e);  
    void set(int a, int b, char c, int d, int e);  
    int b(int, int);
    void b(int);
    int f454fc0(int, int);
    int f4550e0(int);
    int f4551a0(int);
};

struct Sub2 {
    int *f49cc10(int *o, int dx, int dy);
};

struct Sub_2 {
    unsigned char pad0[76];
    int f521e70();
    int f521e30();
    int f521e50();
    int f521e90();
    int f522840(int a, char *b);
    void g(char *, int *);
    void * g();
    int f415470();
};

struct T4 {
    int id;
    unsigned char pad4[36];
    char name[1];
    unsigned char pad29[3];
    char *f525ea0();
};

struct T5 {
    int id;
    float f526000();
};

struct T44f280 {
    void f44f280(int *p);
    void g(int, int, int, int, int);
};

struct __attribute__((aligned(8))) T44f440 {
    unsigned char base_GameState[143564];
    int f44f440(int *p);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) T44f4e0 {
    unsigned char base_GameState[143564];
    int f44f4e0(int *p);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) T44f510 {
    unsigned char base_GameState[143564];
    void f44f510(int *p);
    void h(Entity *, Entity *, int);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) T450530 {
    unsigned char pad0[68];
    char lom_gap_0[68]; void * sub;
    int f450530();
};

struct __attribute__((aligned(8))) T4511a0 {
    unsigned char base_GameState[143564];
    int f4511a0(char *p);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) T4512b0 {
    unsigned char base_GameState[143564];
    int f4512b0(int *p);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) T451340 {
    unsigned char base_Entity[76];
    void f451340(int a);
    void base(int a);
char lom_gap_0[76]; };

struct __attribute__((aligned(8))) T4515d0 {
    unsigned char pad0[116];
    char lom_gap_0[72]; int f74;
    char q[8];
    int f80;
    char r[80];
    char lom_gap_1[20]; int tab[9][17];
    void f4515d0();
char lom_gap_2[612]; };

struct __attribute__((aligned(8))) T451610 {
    unsigned char base_Entity[76];
    int f451610(void *fp);
    int base(void *fp);
char lom_gap_0[76]; };

struct __attribute__((aligned(8))) T4517a0 {
    unsigned char base_Entity[76];
    int f4517a0(void *fp);
    int pre(void *fp);
    Map *get_map();
char lom_gap_0[76]; };

struct T452c20 {
    T452c20 *f452c20(unsigned fl);
    void dt();
};

struct T452ce0 {
    int f00;
    char b04[20];
    int f18;
    int f1c;
    int f20;
    int f452ce0(void *fp);
};

struct T452d80 {
    int f00;
    char b04[20];
    int f18;
    int f1c;
    int f20;
    int f452d80(void *fp);
};

struct __attribute__((aligned(8))) T49aba0 {
    unsigned char pad0[272];
    char lom_gap_0[16]; int f110;
    char lom_gap_1[4]; int f114;
    int f118;
    T49aba0 *f49aba0();
    void a();
};

struct __attribute__((aligned(8))) T49db80 {
    int c0;
    char lom_gap_0[4]; int c4;
    char lom_gap_1[4]; int c8;
    char lom_gap_2[4]; int cc;
    char lom_gap_3[4]; int c10;
    char lom_gap_4[4]; int c14;
    char lom_gap_5[4]; int c18;
    char lom_gap_6[4]; int c1c;
    char lom_gap_7[4]; unsigned char pad20[28];
    char lom_gap_8[28]; int * l;
    int f49db80(int a);
    int n();
    int u();
};

struct __attribute__((aligned(8))) T49dbe0 {
    int c0;
    char lom_gap_0[4]; int c4;
    char lom_gap_1[4]; int c8;
    char lom_gap_2[4]; int cc;
    char lom_gap_3[4]; int c10;
    char lom_gap_4[4]; int c14;
    char lom_gap_5[4]; int c18;
    char lom_gap_6[4]; int c1c;
    char lom_gap_7[4]; int c20;
    char lom_gap_8[4]; int c24;
    char lom_gap_9[4]; int c28;
    char lom_gap_10[4]; unsigned char c2c;
    unsigned char pad2d[15];
    char lom_gap_11[16]; void * l;
    void f49dbe0();
    void ca();
    int d(int, int);
};

struct __attribute__((aligned(8))) T4b0a40 {
    int f0;
    char lom_gap_0[4]; int f4;
    char lom_gap_1[4]; int f8;
    char lom_gap_2[4]; int fc;
    char lom_gap_3[4]; int f10;
    char lom_gap_4[4]; int f14;
    char lom_gap_5[4]; int f18;
    char lom_gap_6[4]; int f1c;
    char lom_gap_7[4]; int f20;
    char lom_gap_8[4]; int f24;
    int f28;
    int f2c;
    int f4b0a40();
    int m(int *, int *, int, int, int);
};

struct __attribute__((aligned(8))) T4b0ab0 {
    int f0;
    char lom_gap_0[4]; int f4;
    char lom_gap_1[4]; int f8;
    char lom_gap_2[4]; int fc;
    char lom_gap_3[4]; int f10;
    char lom_gap_4[4]; int f14;
    char lom_gap_5[4]; int f18;
    char lom_gap_6[4]; int f1c;
    char lom_gap_7[4]; int f20;
    char lom_gap_8[4]; int f24;
    int f28;
    int f2c;
    int f4b0ab0();
    int m(int *, int *, int, int, int);
};

struct __attribute__((aligned(8))) T4b0b20 {
    int f0;
    char lom_gap_0[4]; int f4;
    char lom_gap_1[4]; int f8;
    char lom_gap_2[4]; int fc;
    char lom_gap_3[4]; int f10;
    char lom_gap_4[4]; int f14;
    char lom_gap_5[4]; int f18;
    char lom_gap_6[4]; int f1c;
    char lom_gap_7[4]; int f20;
    char lom_gap_8[4]; int f24;
    int f28;
    int f2c;
    int f4b0b20();
    int m(int *, int *, int, int, int);
};

struct T4b9d00 {
    void f4b9d00(int a, int b, int c);
    void s(int, int, int);
    void z();
};

struct __attribute__((aligned(8))) Tab {
    unsigned char pad0[8];
    ArmyH_5 ** slots;
    unsigned char padc[12];
    int top;
    unsigned char pad1c[8];
    int first;
    unsigned char pad28[18464];
    unsigned char t[40];
    void f4298a0(int key, int *out, int *aux);
    Item * world_find_artifact_in_entities(int, int *, int *);
};

struct Tbl {
    LOMX_D_Tbl
    int d[20];
    int b(int);
    void * b(void *, int);
};

struct Un2 {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    int f54;
    unsigned char pad058[108];
    unsigned char slots[1140];
    int f413530(int a);
};

struct UnitC {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    int f421960();
    int art_type_current_value();
    void *f431160(int);
    int f440e90();
    int f451970();
    int f50fe80();
};

struct __attribute__((aligned(8))) UnitDef {
    unsigned char pad0[36];
    char lom_gap_0[36]; unsigned f24;
    char lom_gap_1[4]; int f28;
    char lom_gap_2[4]; unsigned char pad2c[32];
    char lom_gap_3[32]; int id;
    unsigned f523260(int param);
    void render(void *c, int unused, int key, int act, int frame);  
};

struct UnitR {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    int f41cdf0(int *p);
    int f41cf40(Msg *);
};

struct __attribute__((aligned(8))) UnitRecF {
    int w[250];
char lom_gap_0[104]; };

struct Unpack {
    static int __cdecl f432b30(int packed, int *t, int *b, int *c, int *d);
};

struct __attribute__((aligned(8))) V450490 {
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
    virtual int v16(int *buf);
    unsigned char pad4[64];
    char lom_gap_0[64]; void * sub;
    int f450490();
};

struct __attribute__((aligned(8))) VirtArmy {
    unsigned char pad0[40];
    char lom_gap_0[40]; int f28;
};

struct W4a1B405260 {
    void f405260(void *a, void *b, char *c);
};

struct W4a1B41e1b0 {
    void f41e1b0(int id, unsigned mask);
};

struct W4a4B507260 {
    int f507260(int id);
};

struct W4b1_409840 {
    int f409840(int a, int b);
};

struct W4b1_4297b0 {
    void f4297b0(char *u, int idx, int a, int z);
};

struct W4b1_44c120 {
    int f44c120(char *name, char **u, int *idx);
};

struct W4b2_45c5e0 {
    int f45c5e0(int a, int b, int c);
};

struct W4c1C429090 {
    void f429090(lom_iptr a, int b, lom_iptr c, int d, int e, int f);
};

struct W4c1C43c500 {
    void f43c500(int a, int b, void *p);
};

struct W4c1Dc {
    unsigned char base_Entity[76];
    int f4c;
    int cur;
    unsigned char pad54[112];
    unsigned char slots[1140];
    void f40dd00(void *vm);
    bool f40dfb0();
    W4c1Dc();
    ~W4c1Dc();
};

struct W4c2K7 {
    int f0;
    unsigned char pad004[82];
    short f56;
    int f58;
    int f5c;
    int f4414a0(int j, int k, int *out);
};

struct W4c2Li {
    void f420310();
    void f460440();
    void f4f76b0();
    char * f4fbe60(char *, int);
};

struct W4c2Wa {
    void f4077b0(int a, int b, int *c, int d);
};

#pragma pack(pop)

extern FieldTable tick_alarm_field_table;
extern FieldTable turn_alarm_field_table;
extern Army_5781d0 g_5781d0;
extern S12Tsp * attacking_entity;
extern FormTab g_5787b8;
extern B10bHd * g_5787d8;
extern B10bHd * g_5787e8;
extern B10bHd * stealth_seen_image;
extern B10bHd * detect_thief_image;
extern FieldTable art_node_field_table;
extern NodeT * g_578818;
extern G1DObj18 g_578820;
extern G1DObj80 g_578838;
extern FieldTable art_type_field_table;
extern CurArt * g_5788c4;
extern G1DPair g_5788d0;
extern G1DPair3 g_578980;
extern Barter g_5789e0;
extern Army_578f60 g_578f60;
extern Army_578f68 g_578f68;
extern Obj579008 g_579008;
extern RegB g_579060;
extern BldE * g_579118;
extern G2dGuard g_5792b8;
extern FieldTable g_5792c8;
extern G2dCnt g_5792f4;
extern G2dW * g_5792f8;
extern Tbl g_579300;
extern G7Guard g_5836d0;
extern FieldTable lightning_field_table;
extern ArmyObj_4 g_58446c;
extern FieldTable g_584748;
extern FieldTable g_5848c0;
extern E3Blk spell_cast_data;
extern BarterSlots g_584cd4;
extern SoundManager g_585408;
extern VirtArmy * g_5869f4;
extern Cls4T g_587954;
extern Rec1k g_5a7d90;
extern Army_5a8078 g_5a8078;
extern Rec1k g_5a8080;
extern Sort g_5a9ddc;
extern ArmyQ g_5ad66c;
extern SlotQ g_5ad730;
extern Sub g_5ae8e8;
extern Cls4T spell_table;
extern Army_5aeea0 g_5aeea0;
extern Bits path_step_pool;
extern G11Sb2 g_5cc9e8;
extern D4Bx g_5cca70;
extern CombatSlot g_5ccd74;
extern CombatSlot g_5cce28;
extern G12UM g_5cd18c;
extern Cls4T g_5cd2ec;
extern UnitRecF * g_5cd2f4;
extern Cls4T spell_missile_type_table;
extern Cls4T g_5cd304;
extern Cls4T g_5cd310;
extern Self28 g_5cd31c;
extern Cls4T g_5cd328;
extern Cls4T g_5cd334;
extern ArtReg g_5cd340;
extern G12Guard g_5d2f08;
extern G12Guard g_5d2f0c;
