#pragma once
#include "surf_rec.h"

struct ArmyH_13;
struct ArmyQ;
struct Blit;
struct BufX;
struct Cls7;
struct Cur;
struct D1CdObj;
struct D2Sm;
struct E1Ln;
struct E3Rd;
struct EntR;
struct Entity;
struct EntityTable;
struct G10E1;
struct G10Sk2;
struct G11Ac;
struct G11B;
struct G11En;
struct G11F;
struct G11In;
struct G11N;
struct G11Nd;
struct G11Nd_2;
struct G11Sb;
struct G1BNode;
struct G1BNode2;
struct G1BNodeC;
struct G1CLinkT;
struct G1CNode40dcd0;
struct G2Rec430460;
struct G2dMod;
struct G3CTri;
struct G3SResB;
struct G3USub;
struct G5Pk7;
struct G5Slot;
struct G6Dds;
struct G6It;
struct G8Qe;
struct GameScript;
struct ItY;
struct Item;
struct ListC;
struct Lnk;
struct Net;
struct Node;
struct NodeA;
struct NodeB;
struct NodeC;
struct OhcFx;
struct Prog;
struct Rec;
struct S12Sub2;
struct S12Tsp;
struct SNet;
struct Scen;
struct Slider;
struct Slot;
struct SlotQ;
struct Surf;
struct T4ef6c0;
struct T4f59c0;
struct T4f5ed0;
struct Ui_5d2d10;
struct W4c4Ms;
struct W4c5Sd;

struct A4ad0e0 {
    unsigned char base_Entity[76];
    unsigned char pad04c[152];
    int fe4;
    int f4ad0e0(int);
};

struct Buf2 {
    char *data;
    int p04;
    unsigned size;
    int p0c;
    unsigned pos;
    char * gets(char *, int);  
};

struct BufX {
    int *p;
    int n;
    int one;
    void f49dd20(char *);
};

struct C9X {
    unsigned char base_Entity[76];
    unsigned char pad04c[156];
    int fe8;
    int f4ad1a0(int);
};

struct Cls2 {
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual int vslot14();  
};

struct Cls3 {
    virtual int get_link();  
};

struct Cls5 {
    ~Cls5(); virtual void scalar_dtor_slot(unsigned);
    int vslot10(void *);  
};

struct Cls72 {
    int ret1();  
};

struct CoreObj {
    unsigned char base_Entity[76];
    int f4c;
    int f50;
    int f54;
    int f58;
    int f5c;
    unsigned char pad060[8];
    float radius;
    float f6c;
    unsigned f70;
    unsigned char pad074[8];
    int f7c;
    int f80;
    int f84;
    int f88;
    int f8c;
    int f90;
    unsigned char pad094[12];
    int fa0;
    int fa4;
    int fa8;
    int fac;
    float dx;
    float dy;
    float fb8;
    int fbc;
    int fc0;
    float fc4;
    float angle;
    unsigned char pad0cc[12];
    int fd8;
    unsigned char pad0dc[8];
    S12Sub2 *fe4;
    S12Sub2 *fe8;
    unsigned char pad0ec[4];
    float ff0;
    float ff4;
    unsigned char pad0f8[36];
    float f11c;
    float f120;
    unsigned char pad124[32];
    int f144;
    void f4adc70();
    void f4aec10();
};

struct CoreObj_2 {
    int f4d5f20(unsigned, int, int *);
};

struct CoreObj_3 {
    char *data;
    int size;
    void f4279d0(int, void *);
};

struct CoreObj_4 {
    char *data;
    int size;
    void f427a40(int *, void *);
};

struct CoreObj_5 {
    int on;
    int f49d890(unsigned, int);
};

struct CoreObj_6 {
    unsigned char pad000[8];
    void **slots;
    char q[12];
    int max_used;
    char r[8];
    int first;
    void f4fbff0(int);
};

struct CoreObj_7 {
    unsigned char pad000[40];
    int f28;
    unsigned char pad02c[72];
    int f74;
    int f78;
    void f4f1650(void *, int);
};

struct CoreObj_8 {
    unsigned char base_Entity[76];
    unsigned char pad04c[56];
    int f84;
    void * f4f0fa0(int);
};

struct Core_5838a8 {
};

struct Core_584790 {
};

struct Cur {
    int kind;
    unsigned char val[4];
    int mode;
    int wc;
    int v4;
    Cur *next;
    int w18;
    int w1c;
    int w20;
    int w24;
    int w28;
    char b2c;
    unsigned char pad02d[3];
    int w30;
    int w34;
    int n38;
    signed char b3c[4];
    signed char b40[4];
    int b;
    int w48;
    int w4c;
    int w50;
    int w54;
    Cur * f50b770();
    void f51bc30();
};

struct D1Ar {
    unsigned char pad000[152344];
    char lom_gap_0[1440]; int f25318;
    char lom_gap_1[4]; unsigned char pad2531c[636];
    char lom_gap_2[300]; int f25598;
    int f2559c;
    lom_iptr f255a0;
    int d1_5003d0(int);  
};

struct D1Cd2 {
    unsigned char pad000[8];
    int m8;
    char name[260];
    char *dir;
    int m114;
    int m118;
    int m11c;
    int m120;
    int m124;
    void *m128;
    int m12c;
    int f130;
    unsigned char pad134[308];
    int m268;
    int m26c;
    unsigned char pad270[1040];
    int a680;
    unsigned char pad684[4];
    int a688;
    int m68c;
    unsigned char pad690[28];
    int f6ac;
    int m6b0;
    int m6b4;
    unsigned char pad6b8[24];
    int m6d0;
    int m6d4;
    unsigned char pad6d8[9488];
    unsigned char m2be8[4];
    unsigned char pad2bec[131868];
    unsigned char bA[36];
    unsigned char bB[36];
    unsigned char bC[36];
    unsigned char bD[36];
    unsigned char pad22f98[36];
    unsigned char bE[36];
    unsigned char pad22fe0[176];
    GameScript *m23090;
    unsigned char pad23094[528];
    int m232a4;
    unsigned char sl[8192];
    unsigned char pad252a8[164316];
    void f49aae0();
    void f4feac0(unsigned);
    void f4feb10(char *, int *);
    void f4fec80();
    void f4fed50();
    void f4fee00(char *);
};

struct D1Ce {
    virtual void va();
    int i4;
    char lom_gap_0[4]; int i8;
    char lom_gap_1[4]; int ic;
    char lom_gap_2[4]; unsigned char m[32];
    void f4f5750();
char lom_gap_3[8]; };

struct E1Sx {
    unsigned char base_G2BQ[160];
    void ai_group_lists_reset();
    void f438230(int *, int, int, unsigned);
    void f4385d0(int, unsigned, unsigned);
    void f4387a0(int);
};

struct E2Cs {
    unsigned char pad000[24];
    int st;
    G11N *own;
    int id;
    int id2;
    int best;
    int tgt;
    int *arr;
    int n;
    int w38;
    int ticks;
    void f4bace0();
};

struct E2Ed {
    char **v;
    int n;
    int flags;
    int name_list_find(char *);
};

struct __attribute__((aligned(8))) E2Gs4bbd00 {
    unsigned char base_E2Gf[143564];
    int f4bbd00(int *);
char lom_gap_0[25380]; };

struct E3Ent {
    char *name;
    lom_iptr val;
    char *p8;
    char *pc;
};

struct E3Lst {
    unsigned char pad000[8];
    char lom_gap_0[8]; int f8;
    char lom_gap_1[4]; unsigned char pad00c[8];
    char lom_gap_2[8]; int f14;
    char lom_gap_3[4]; unsigned char pad018[4];
    S12Tsp *recs;
    unsigned char pad020[4];
    char lom_gap_4[4]; int n;
    void f4f5cb0(int);
    int build_sorted_a();  
    void build_sorted_b();  
    void f51ac00(void *);
};

struct E3Rd {
    char *buf;
    int status;
    char lom_gap_0[4]; int len;
    char lom_gap_1[4]; unsigned flags;
    int w10;
    E3Rd * f4fe720(char *, unsigned, char *, int, int);
};

struct E4Th3 {
    int p[8];
    void map_pathfinder_free();
};

struct FP {
};

struct FP2 {
};

struct FaithSel {
    int count;
    int p4;
    int *arr;
    void f4b0e00();
    int mount_types_alloc(int);
};

struct G10An {
    unsigned char pad000[8];
    float v;
    int fc;
    int f10;
    char q[8];
    int f1c;
    char r[12];
    int f2c;
    void f4f6790();
};

struct __attribute__((aligned(8))) G10Ang {
    int p0;
    char lom_gap_0[4]; float v;
    void f4f2b80(float);
};

struct G10Ang2 {
    int p0;
    float v;
    float f4f2bc0();
};

struct G10Ang3 {
    int p0;
    float v;
    void f4f2c40(float);
};

struct G10C98 {
};

struct G10Ds {
    unsigned char pad000[276];
    void *o;
    void *b;
    void f4f5300();
};

struct G10E2 {
    int p0;
    int k4;
    unsigned char pad008[32];
    int f28;
    unsigned char pad02c[24];
    int f44;
    unsigned char pad048[20];
    int k5c;
    unsigned char pad060[8];
    int f68;
    void f4f0c20();
};

struct G10Fi {
    void *p;
    unsigned char pad004[8];
    char lom_gap_0[8]; unsigned char fl;
    unsigned char pad00d[3];
    void f4fe9c0();
};

struct G10Fk {
    unsigned char pad000[8];
    char lom_gap_0[8]; void **arr;
    unsigned char pad00c[12];
    char lom_gap_1[12]; int hi;
    char lom_gap_2[4]; unsigned char pad01c[8];
    char lom_gap_3[8]; int lo;
    EntR * f4fbf80(int, EntR *);
};

struct G10Fp {
    void *p;
    void f4f56c0();
};

struct __attribute__((aligned(8))) G10Fx {
    int p[2];
    char lom_gap_0[4]; int v;
    char pc;
    unsigned char pad00d[3];
    void f4f56e0(int);
};

struct G10Nop {
    void f4f2be0(int);
};

struct G10Nop2 {
    void f4f2bf0(int, int);
};

struct G10Nop3 {
    void f4f2c00();
};

struct G10Pt {
    unsigned char pad000[272];
    char lom_gap_0[48]; char *name;
    char * f4fe5b0(char *);
};

struct __attribute__((aligned(8))) G10Rc {
    int l;
    char lom_gap_0[4]; int t;
    char lom_gap_1[4]; int r;
    char lom_gap_2[4]; int b;
    char lom_gap_3[4]; unsigned char pad010[32];
    char lom_gap_4[32]; unsigned flags;
    char lom_gap_5[4]; unsigned char pad034[16];
    char lom_gap_6[16]; int k44;
    void f4ba1c0(int);
};

struct G10Sk2 {
    unsigned char pad000[276];
    char *base;
    char ***sp;
    int f4f5690(int);
};

struct G10Sv {
    void f4f2bd0();
};

struct G10Sv2 {
    void * f4f2c10(unsigned char);
};

struct G10T0 {
    void f4f0060();
};

struct G10T02 {
    void f4f10c0();
};

struct G10T03 {
    void f4f1120();
};

struct G10T04 {
    void f4f1a80();
};

struct G10T05 {
    void f4f1aa0();
};

struct G10T2 {
    unsigned char pad000[1];
    void f5000d0();
};

struct G10T4 {
    unsigned short lo;
    unsigned short hi;
    void *p4;
    void *p8;
    void *pc;
    void f4f3740();
};

struct G10T5 {
    char fl;
    unsigned char pad001[3];
    void *p4;
    void f4f3790();
};

struct G10T6 {
    unsigned short lo;
    unsigned short hi;
    unsigned char pad004[8];
    int fc;
    void *pc;
    void f4f37d0();
};

struct G10Tm {
    unsigned char pad000[756];
    unsigned char n[4];
    void f4fdc30();
};

struct G10Vf {
    unsigned char pad000[296];
    char lom_gap_0[56]; void *m;
    void f4feaf0();
};

struct G11Ac {
    int w[8];
    G11Ac *next;
    int f50b940(G11Ac *);
};

struct G11Ar {
    unsigned char pad000[104];
    int f68;
    unsigned char pad06c[4];
    SlotQ *arr;
    int n;
    unsigned char pad078[104];
    unsigned char sub[4];
    void f51b820();
    void f51b890(int);
};

struct G11B {
    G11B * f51bc20();
};

struct G11En {
    int a;
    char lom_gap_0[4]; int b;
    char lom_gap_1[4]; int c;
    char lom_gap_2[4]; int d;
    char lom_gap_3[4]; int e;
    G11En *next;
    unsigned char pad018[264];
    char lom_gap_4[68]; int w120;
};

struct __attribute__((aligned(8))) G11F {
    int a;
    int b;
    int c;
    G11F * f524090();
};

struct G11In {
    int a;
    char lom_gap_0[4]; int pad0[3];
    char lom_gap_1[12]; int w[22];
    char lom_gap_2[44]; int d68;
    int pad1;
    char lom_gap_3[4]; int d70;
    char lom_gap_4[4]; int pad2[17];
    int db8;
    int dbc;
    int pad3[8];
    char lom_gap_5[4]; unsigned char pad0e0[28];
    G11In *self;
    G11In * f51b790();
};

struct G11Lm {
    unsigned char pad000[620];
    void *hwnd;
    void f505d00(char *, char *, char *);
};

struct G11Nd {
    int w[5];
    char lom_gap_0[20]; G11Nd *next;
    int f509f50(void *);
};

struct G11Nd_2 {
    int w[5];
    G11Nd_2 *next;
    int f509fc0(void *);
};

struct G11Own {
    unsigned char pad000[72];
    int bit;
    int f4c;
    void f507b00(int);
};

struct G11Pl {
    G11Nd *head;
    G11Nd * f50bfe0();
};

struct G11Qg8 {
    int w[8];
    int f50b880(int, int *);
};

struct G11R {
    int w[32];
    int f51c980(int, int);
};

struct G11S7 {
    int v;
    int * f509f40();
};

struct G11Sb {
    unsigned char pad000[24];
    int f18;
    int f1c;
    unsigned char pad020[16];
    int f30;
    int f34;
    int f38;
    int f3c;
    unsigned char pad040[44];
    int n;
    unsigned char pad070[112];
    G11Sb * ai_plan_attack_ctor();
    void ai_plan_attack_reset();
    void f51bc00();
};

struct G1BVmR {
    int f4d5fa0(void *, int *);
};

struct __attribute__((aligned(8))) G1CGs411220 {
    unsigned char pad000[18360];
    char lom_gap_0[11048]; int mode;
    int f411220(int *);
};

struct __attribute__((aligned(8))) G1CNode40dcd0 {
    unsigned char pad000[64];
    char lom_gap_0[64]; int next;
    G1CNode40dcd0 * f40dcd0();
};

struct G1CPoolT {
    void *freeList;
    void * f42d440();
};

struct G3CHold8 {
    int a;
    int b;
    void *obj;
    void rel();  
};

struct __attribute__((aligned(8))) G3CTri {
    int a;
    int b;
    int c;
    G3CTri * init();  
};

struct G3DList {
    int f0;
    int pad4;
    int f8;
    int pad;
    int f10;
    unsigned char pad014[1476];
    int f5d8;
    unsigned char pad5dc[4];
    int f5e0;
    void reset();  
};

struct G3EFind2 {
    unsigned char pad000[20];
    int ids[144];
    int ids2[144];
    int n;
    int find(int, int *);  
};

struct G3EInit {
    int f0;
    void *arr;
    int f8;
    int fc;
    int f10;
    char lom_gap_0[4]; int f14;
    char lom_gap_1[4]; int f18;
    char lom_gap_2[4]; int f1c;
    char lom_gap_3[4]; int f20;
    char lom_gap_4[4]; int f24;
    char lom_gap_5[4]; int f28;
    int f2c;
    int f30;
    int f34;
    int f38;
    int f3c;
    int f40;
    int f44;
    int f48;
    int f4c;
    int f50;
    void init();  
};

struct G3ELt {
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
    int pad[20];
    float f54;
    int pad2[3];
    int f64;
    int pad3[4];
    int f78;
    void dec(char);  
};

struct G3EPool {
    unsigned char pad000[4];
    int *arr;
    int pad;
    int fc;
    void f46ba30();
};

struct G3ERb {
    unsigned char pad000[1172];
    int n;
    int rebind(int, int);  
};

struct G3GList2 {
    unsigned char pad000[12];
    int fc;
    int pad;
    int ids[288];
    int n;
    unsigned char pad498[328];
    int f5e0;
    unsigned char arr[160];
    void f462d80();
    void lst_clear_groups();
};

struct G4Rect {
    int left;
    int top;
    int right;
    int bottom;
};

struct __attribute__((aligned(8))) G5GsH {
    unsigned char base_GameState[143564];
    int f483a10(void *, char *, char *);
char lom_gap_0[25380]; };

struct G5Prog4 {
    unsigned a;
    int *b;
    int cap;
    int pos;
    int mode;
    void f4876c0(int);
};

struct G8Px {
    int cap;
    char lom_gap_0[4]; int cnt;
    void *data;
    int f4c3a30(int);
};

struct G8TnN {
    unsigned char pad000[3364];
    G11Ac *head;
    unsigned char padd28[4188];
    void f4bc9c0(ArmyQ *);
};

struct __attribute__((aligned(8))) G9TmC {
    int f0;
    char lom_gap_0[4]; unsigned char pad004[12];
    char lom_gap_1[4]; unsigned char dflt[412];
    char lom_gap_2[12]; int f1ac;
    char lom_gap_3[4]; unsigned char pad1b0[12];
    char lom_gap_4[12]; char cs[24];
    void region_map_free();
};

struct GS4 {
    unsigned char pad000[19776];
    unsigned char tab[4];
    int make(void *);  
};

struct Holder2 {
    unsigned char pad000[20];
    int f14;
    int f18;
    unsigned char pad01c[12];
    int id;
    ItY *spr;
    int f4f5a10(int, int);
};

struct Holder3 {
    unsigned char pad000[20];
    int f14;
    int f18;
    unsigned char pad01c[12];
    int id;
    ItY *spr;
    int f4f5a50(int, int);
};

struct Holder4 {
    unsigned char pad000[44];
    ItY *spr;
    void f4f5b50(int);
};

struct List3c {
    void *head;
    int f4;
    char lom_gap_0[4]; int f8;
    int busy;
    void remove(int, int);  
};

struct MisTab {
    int cap;
    int count;
    Rec *buf;
    int add(Rec *);  
};

struct ModPool {
    G2dMod *head;
    G2dMod * f453a60();
};

struct NetBase {
    int a;
    int b;
    int c;
    char *buf;
    char cs[24];
    void f4c4e60();
    void f4c4eb0(int);
    int net_byte_queue_put_msg(char *, int);
    int f4c5140();
    void net_byte_queue_reset();
};

struct Node {
    int kind;
    int f4;
    int f8;
    int f0c;
    unsigned f10;
    Node *next;
    unsigned char pad018[4];
    Node *next_1c;
    int unit_effect_load(void *);
    int unit_effect_save(void *);
};

struct Pool {
    char *buf;
    void f4b9b20();
    void f4b9b30();
};

struct Pool172 {
    int f0;
    char lom_gap_0[4]; int count;
    void *arr;
    int alloc(int);  
};

struct Pool30 {
    int count;
    int f4;
    void *arr;
    int alloc(int);  
};

struct Pool47 {
};

struct Pool58 {
    unsigned char pad000[8];
    char lom_gap_0[8]; Entity **slots;
    int *ac;
    int cap;
    char lom_gap_1[4]; unsigned char pad014[4];
    char lom_gap_2[4]; int f18;
    void *arr;
    int f20;
    char lom_gap_3[4]; int f24;
    int setup(int, int, int);  
    void f4fd6b0();
};

struct Pool7 {
    Cls7 *head;
    Cls7 * f47e9c0();
};

struct __attribute__((aligned(8))) PoolX {
    unsigned char base_G6ImpArr[8];
    int graphic_table_allocate(int);
    G3SResB * graphic_slot_at(int);
    int graphic_free_index(int);
    int graphic_new_page(int, int, int);
    int graphic_new_doodad(int, int, int, int, int);
    int graphic_new_animation(int, int, int, int, int);
    int graphic_new_slider(int);
    int graphic_new_bargraph(int);
    int graphic_new_container(int);
    int graphic_new_selection_box(int *);
    int graphic_new_imp(void *, BufX *);
    int graphic_new_blank_imp_player();
char lom_gap_0[8]; };

struct Pool_2 {
    Node *free;
    Node * unit_modifier_pool_alloc_node();
    void unit_effect_list_free_chain(Node *);
};

struct RecList {
    int cap;
    int count;
    Rec *buf;
    Rec * rec_at(int);  
};

struct Reg9 {
};

struct Ring {
    int head;
    int tail;
    void *arr;
    int esz;
    char *buf;
    char *tmp;
    void *cmp;
    void ring_queue_push(G5Pk7 *);
    int ring_queue_pop(void *);
    int * ring_queue_iter_next(int *);
    int * f4c4cf0();
    int ring_queue_count();
    void ring_queue_reset();
    void ring_queue_set_head(int);
    void f5261a0(int);
    int f526210(int, int);
    void f526250(int, int);
    int f5262b0();
    int f5262c0(int, int *, int *);
};

struct Self20 {
    void f42dc60(int);
};

struct Self54 {
    unsigned char base_Entity[76];
    int f49d6a0(int, int);
};

struct Self55 {
    unsigned char base_Entity[76];
    unsigned char pad04c[8];
    int f54;
    unsigned char pad058[12];
    int f64;
    unsigned char pad068[116];
    void f4a9b90(int);
};

struct Self58 {
    unsigned char base_PathMark[76];
    unsigned char pad04c[120];
    int f4ada10(void *);
};

struct Self59 {
    unsigned char base_Entity[76];
    unsigned char pad04c[4];
    int f50;
    void f4aeff0(Entity *);
};

struct Self60 {
    ItY *s[3];
    int f4b0700(void *, int, int);
};

struct Self61 {
    unsigned char base_PathMark[76];
    unsigned char pad04c[40];
    int f4f0c80(void *);
};

struct Self62 {
    unsigned char base_PathMark[76];
    unsigned char pad04c[32];
    int f4f0d80(void *);
};

struct Sub1 {
    void *f0;
    void *f4;
    void *f8;
    unsigned char pad00c[4];
    int f10;
    void f42d850(Blit *, int, int);
    void f4b0460(Blit *, int, int);
};

struct Sub68 {
    void f40a9d0(void *, Entity *);
};

struct T46da20 {
    int f0;
    int f4;
    void *arr;
    void f46da20();
};

struct T47cb00 {
    unsigned char pad000[44];
    char lom_gap_0[44]; void *a;
    char q[136];
    char lom_gap_1[80]; void *b;
    char r[4];
    void *c;
    void f47cb00();
};

struct __attribute__((aligned(8))) T47cdd0 {
    unsigned char pad000[68];
    char lom_gap_0[68]; int f44;
    char lom_gap_1[4]; int f48;
    char lom_gap_2[4]; int f4c;
    char q[20];
    int f64[2];
    int f6c;
    int f70;
    int f74;
    int f78;
    int f7c;
    int f80;
    int f47cdd0(void *);
};

struct T491c90 {
    int n;
    void *a;
    void f491c90(int);
};

struct T49d7c0 {
    unsigned char pad000[28];
    char lom_gap_0[28]; unsigned short *c1c;
    int f49d7c0(int, int, int, int);
};

struct T49d840 {
    int f49d840(int, int, int, int);
};

struct T49dae0 {
    int c0;
    char lom_gap_0[4]; int c4;
    char lom_gap_1[4]; int c8;
    char lom_gap_2[4]; int cc;
    char lom_gap_3[4]; int c10;
    char lom_gap_4[4]; int c14;
    char lom_gap_5[4]; int c18;
    unsigned short *c1c;
    int c20;
    char lom_gap_6[4]; int c24;
    char lom_gap_7[4]; int c28;
    char lom_gap_8[4]; unsigned char pad02c[16];
    char lom_gap_9[16]; void *l;
    int f49dae0(void *);
};

struct __attribute__((aligned(8))) T4ad0d0 {
    unsigned char pad000[100];
    char lom_gap_0[68]; int f64;
    void * f4ad0d0();
};

struct T4ad840 {
    int f4ad840(void * );
};

struct __attribute__((aligned(8))) T4af140 {
    int f0;
    char lom_gap_0[4]; int f4;
    char lom_gap_1[4]; int f8;
    char lom_gap_2[4]; int fc;
    char lom_gap_3[4]; int f10;
    char lom_gap_4[4]; int f14;
    char lom_gap_5[4]; int f18;
    int f1c;
    int f20;
    int f24;
    int f28;
    int f2c;
    int f30;
    int f4af140();
};

struct __attribute__((aligned(8))) T4af1b0 {
    int f0;
    char lom_gap_0[4]; int f4;
    char lom_gap_1[4]; int f8;
    char lom_gap_2[4]; int fc;
    char lom_gap_3[4]; int f10;
    char lom_gap_4[4]; int f14;
    char lom_gap_5[4]; int f18;
    int f1c;
    int f20;
    int f24;
    int f28;
    int f2c;
    int f30;
    int f4af1b0();
};

struct __attribute__((aligned(8))) T4af220 {
    int f0;
    char lom_gap_0[4]; int f4;
    char lom_gap_1[4]; int f8;
    char lom_gap_2[4]; int fc;
    char lom_gap_3[4]; int f10;
    char lom_gap_4[4]; int f14;
    char lom_gap_5[4]; int f18;
    int f1c;
    int f20;
    int f24;
    int f28;
    int f2c;
    int f30;
    int f4af220();
};

struct T4af280 {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    int f14;
    int f18;
    int f1c;
    int f20;
    int f24;
    int f28;
    int f2c;
    int f30;
    void f4af280();
};

struct T4b05e0 {
    void *f0;
    void *f4;
    void *f8;
    int f4b05e0(int, int, int, int);
};

struct T4b0670 {
    void *f0;
    void *f4;
    void *f8;
    int f4b0670(int, int, int, int);
};

struct T4b0990 {
    void *f0;
    void *f4;
    void *f8;
    void f4b0990(int);
};

struct __attribute__((aligned(8))) T4ba1e0 {
    unsigned char pad000[48];
    char lom_gap_0[48]; unsigned char f30;
    int f4ba1e0(int, int);
};

struct __attribute__((aligned(8))) T4ba200 {
    unsigned char pad000[48];
    char lom_gap_0[48]; unsigned char f30;
    int f4ba200(int);
};

struct __attribute__((aligned(8))) T4bee20 {
    unsigned char pad000[3492];
    char lom_gap_0[76]; unsigned char a[2176];
    void f4bee20(int);
char lom_gap_1[256]; };

struct T4ef6c0 {
    T4ef6c0 * f4ef6c0(unsigned);
};

struct T4f59c0 {
    T4f59c0 * f4f59c0(unsigned);
};

struct T4f5bb0 {
    unsigned char pad000[20];
    char lom_gap_0[20]; int f14;
    char lom_gap_1[4]; int f18;
    char lom_gap_2[4]; unsigned char pad01c[16];
    char lom_gap_3[16]; void *f2c;
    int f4f5bb0(void *);
};

struct T4f5ed0 {
    T4f5ed0 * f4f5ed0(unsigned);
};

struct T4f6630 {
    unsigned char pad000[8];
    char lom_gap_0[8]; void **slots;
    char q[12];
    char lom_gap_1[12]; int max_used;
    void f4f6630(int);
};

struct T4f6a50 {
    unsigned char pad000[44];
    char lom_gap_0[44]; void *f2c;
    int f4f6a50(int, int, int);
};

struct __attribute__((aligned(8))) T4fbad0 {
    unsigned char base_EntityTable[56];
    int f4fbad0();
char lom_gap_0[56]; };

struct T509630 {
    int f0;
    unsigned char pad004[20];
    char lom_gap_0[16]; int f18;
    char lom_gap_1[4]; unsigned char pad01c[8];
    char lom_gap_2[8]; int *f24;
    unsigned char pad028[4];
    int f2c;
    int f509630(int, int);
};

struct T521ef0 {
    unsigned f521ef0();
};

struct T522820 {
    int f522820();
};

struct __attribute__((aligned(8))) T525ee0 {
    unsigned char pad000[40];
    char lom_gap_0[32]; char buf[1];
    int f525ee0(char *);
};

struct T6 {
    int w[9];
    int f528490();
};

struct TdQ {
    int tileset_load(int);
};

struct Vis {
    int *dist;
    int *cost;
    int cap;
    int pc;
    void *cur;
    void *prev;
    void *list;
    void *freel;
    void f531b20(int);
    void f531bf0();
    void f531c70(int);
    int map_tile_distance_squared(int, int);
    int f531ed0(int);
    void f533110(void *, int *);
    int f533370(char *, int, int, int *, unsigned char *, int *, int, int);
};

struct Ar2 {
    unsigned char pad000[64];
    int w;   
    int h;   

    int f45a620(int a1, int *a2, int *a3);
    int f45aa30(int a1, int *a2, int *a3);
    int f45ac60(int a1);
};

struct Blk {
    int v[16];   
};

struct B5876 {
    int pad[24];   
    Blk blk;   
    unsigned char pad0a4[256];
    int ox;   
    int oy;   
    unsigned char pad1ac[64];
    int f1ec;   
    int f1f0;   
    unsigned char pad1f4[8];
    int f1fc;   
    int f200;   
    unsigned char pad204[20];
    int f218;   
    int f21c;   
    unsigned char pad220[12];
    int f22c;   
    int f230;   
    int f234;   
    int f238;   
    int f23c;   
    int f240;   
    int f244;   
    int f248;   
    int f24c;   
    int f250;   
    int f254;   
    int f258;   
    int f25c;   
    int f260;   
    int f264;   
    int f268;   
    int f26c;   
    unsigned char pad270[131124];
    int f202a4;   
    int f202a8;   
    char **tab;   
    int f202b0;   
    int f202b4;   
    int f202b8;   
    int f202bc;   
    int f202c0;   
    int f202c4;   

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
    int f469ae0(void *a1);
    void f469b10(void *a1);
    void f469d80(int a1);
    void f469e80(int a1);
    int load();   
    void set(int a1);   
    int f504b80();
    int f504ce0(int a1, int a2);
    void f511510();
    void f511ad0();
    void f512300(void *a1, int a2);
    void f512350(int a1, int a2);
    void f5179f0(int a1, int a2);
    int f517a50(int a1, int a2);
    void f518560(int a1);
    void f518580(int a1);
    void map_view_alloc_vertex_grid();
    int f519b30(int a1);
    int map_view_pick_tile_at_point(int a1, int a2, int *a3);
    void f51ab30(int a1, int a2, int a3, int a4);
    int int_(int a1, int a2, int a3);
    void go(float *a1);
    int g(int a1, int a2);
    int f(int a1, int a2);
};

struct D1CdObj {
    D1CdObj *p0;   
    union {
        char b4;   
        int i4;
    };
    void *info;   
    G10Sk2 *pc;   
    unsigned char pad010[8];
    int sz;   

    void f4f5800();
    void f4f58d0();
    void f4f5900(int a1);
    int f4f5940();
};

struct D1Od {
    unsigned char pad004[48];
    char lom_gap_0[4]; unsigned f34;   
    void *f38;   
    int p3c;   
    char lom_gap_1[4]; int f40;   
    void *f44;   
    unsigned char pad048[12];
    int f54;   
    int f58;   
    char lom_gap_2[4]; int f5c;   
    char lom_gap_3[4]; int f60;   
    char lom_gap_4[4]; int f64;   

    virtual void v0();
    virtual void v1(int *a1);
    virtual void v2(int *a1);
    virtual void v3(int a1, int a2);
    virtual void v4();
    int f4f2de0(int a1, unsigned a2, int *a3);
    unsigned short imp_sprite_current_frame_index();
    int f4f4cf0(char *a1, int a2, unsigned a3, unsigned a4, int a5, int *a6);
    int f4f4d20(char *a1, lom_iptr a2, int a3, unsigned a4, unsigned a5, int a6, int *a7, unsigned a8);
};

struct D2Cb9 {
    int f449ab0(char *a1, int a2);
};

struct D2Cmd {
    int kind;   
    int a[12];   

    void f51b760();
};

struct D2LE {
    unsigned char pad000[20];

    void f4bd210(void *a1);
};

struct D2Ld {
    unsigned char pad000[16];
    char lom_gap_0[16]; int f10[22];   
    char lom_gap_1[44]; int f68;   
    int f6c;   
    void *f70;   
    int f74;   
    char f78[64];   

    int f51c790(void *a1);
};

struct D4Tn {
    int f4bcbd0(void *a1);
};

struct D5Mv {
    unsigned char pad000[144036];
    int sel;   
    unsigned char pad232a8[27596];

    int f501520(ArmyH_13 *a1, int a2);
};

struct D5Pick {
    int f0;   
    int f4;   
    int f8;   
    void *recs;   
    int f10;   
    int nOpt;   
    int *first;   
    int *start;   
    int *count;   
    int *out;   
    int f28;   
    int nSlot;   
    int outn;   
    int out_34;   
    int *marks;   

    int f5091c0();
    int * f509280(int a1, int *a2);
    int * tileset_self_match(int a1);
    void f509680();
};

struct E1Ln {
    unsigned char pad004[56];
    char lom_gap_0[56]; E1Ln *next;   

    virtual void * v0(int a1);
    void clear();
};

struct __attribute__((aligned(8))) E1Pe {
    char b[7556];   

    void f4bbf80(int a1, int a2, int a3);
char lom_gap_0[828]; };

struct E1Sb {
    void f51f4f0(int a1);
    void f51fe70(Scen *a1);
};

struct E1T {
    void f4e7ea0();
};

struct E2Cl3 {
    int f4c1ed0(int *a1);
};

struct E2Cl4 {
    int f4c25a0(int *a1);
};

struct G1BNode {
    unsigned char pad000[68];
    char lom_gap_0[12]; G1BNode *f44;   

    void f40b0d0();
};

struct G1BNode2 {
    unsigned char pad000[56];
    G1BNode2 *f44;   

    void f40c5a0();
};

struct G5NetMsg {
    int f5047d0(int a1);
};

struct G5PlB {
    unsigned char pad000[5544];
    int f15a8;   
    unsigned char pad15ac[44];
    unsigned char f15d8;   
    unsigned char pad15d9[3];
    int f15dc;
    unsigned char pad15e0[1956];

    int player_is_local();
    void f4bc9c0(Cur *a1);
    void f4bcb20();
};

struct G5PlD {
    int player_set_leader_unit_type(int a1);
};

struct G5Prog7 {
    int f487650(int a1);
};

struct G5ResN {
    unsigned char pad000[144036];
    int cur;   
    int slot[8][256];   
    unsigned char pad252a8[164084];
    SNet *cu;   

    int f52cdb0(int a1);
    int f52cef0(int a1, int a2);
};

struct G5S2 {
    unsigned char pad000[8];
    Entity **items;   
    unsigned char pad00c[4];
    int cnt;   
    unsigned char pad014[16];
    int first;   

    int map_write_scenario_sprites(void *a1);
};

struct G5S3 {
    int scenario_flags_write(void *a1);
};

struct G5S5 {
    unsigned char pad000[4];
    int f4;
    void **arr;   
    unsigned char pad00c[4];
    int n;   

    int f4f7120(void *a1, int a2, int a3);
    void f4fd670();
};

struct G5S8 {
    int f4a5390(void *a1);
};

struct G5Scan {
    unsigned char pad000[8];
    char lom_gap_0[8]; G10E1 **arr;   
    char q[12];   
    char lom_gap_1[12]; int max_used;   
    char lom_gap_2[4]; char r[8];   
    char lom_gap_3[8]; int first;   

    void f481240();
    void f4f7770();
    void f4f77c0();
    void f4f7800();
    void f4f7850();
    void f4f7890();
    void f4f78e0();
    void f4f7930();
    void f();
};

struct G5Sl {
    int f4bb0c0(int a1);
    int f4bb0e0(int a1);
    int player_is_local();
};

struct G5Slot {
    G5Slot * f52b5b0();
    void f52b600();
};

struct G5XferF {
    int net_clear_player_wait_bit(int a1);
};

struct G5XferG {
    int f4b4a50();
};

struct Holder_2 {
    void *vt;   
    unsigned char pad004[68];
    int f48;   
    int f4c;   

    int f4154a0();
    signed char f4e72b0(int a1);
    void army_layout_unit_groups();
};

struct ListC {
    NodeA *head;   
    NodeA *pool;   
    int cnt;   
    int mode;   
    NodeA *cur;   

    int tick_alarm_list_insert(NodeA *a1, int a2);
    int tick_alarm_list_cancel(int a1);
    NodeA * tick_alarm_node_alloc();
    void tick_alarm_node_recycle(NodeA *a1);
    void tick_alarm_list_clear();
    void tick_alarm_list_run(void *a1, unsigned a2, unsigned a3);
    int tick_alarm_list_load(int *a1);
    int tick_alarm_list_save(int *a1);
    int turn_alarm_list_insert(NodeB *a1, int a2);
    int turn_alarm_list_cancel(int a1);
    NodeB * turn_alarm_node_alloc();
    void turn_alarm_node_recycle(NodeB *a1);
    void turn_alarm_list_clear();
    void turn_alarm_list_run(void *a1, int a2, int a3);
    int turn_alarm_list_load(int *a1);
    int turn_alarm_list_save(int *a1);
    unsigned event_alarm_list_insert(G1BNodeC *a1, unsigned a2, unsigned a3, int a4, int a5);
    int event_alarm_list_cancel(int a1);
    int event_alarm_list_find_by_key(unsigned a1, int a2);
    G1BNodeC * event_alarm_node_alloc();
    void event_alarm_node_recycle(G1BNodeC *a1);
    void event_alarm_list_clear();
    int event_alarm_list_load(int *a1);
    int event_alarm_list_save(int *a1);
    void f40e220();
    void champion_brain_list_free();
    int champion_brain_list_set(NodeC *a1);
    int champion_brain_list_remove(int a1);
    int f40f1c0(void *a1, int a2, unsigned a3, int a4);
    int champion_brain_list_enum_matching(GameScript *a1, unsigned a2, lom_svpay a3, unsigned a4, int a5);
    NodeC * champion_brain_alloc();
    void champion_brain_recycle(NodeC *a1);
    void champion_brain_list_clear();
    void f40f460(GameScript *a1);
    void * champion_brain_list_find(int a1);
    int champion_brain_list_load(int *a1);
    int champion_brain_list_save(int *a1);
    void f469d80(float a1);
    void f469e80(float a1);
    ListC * display_lock_render_buffer();
    void display_unlock_render_buffer(ListC *a1);
    lom_iptr f482ac0(int a1, int a2);
    void f495370(char *a1);
    void f495db0(void *a1, int a2, int a3);
    int f4a4b00(int a1);
    void f4a4f20(int a1, int a2, int a3);
    void f4a9ca0(int a1);
    int f4bbf80(int a1, int a2, int a3);
    int f4c10e0();
    int region_map_free();
    void region_map_alloc(int a1, int a2);
    int f4ef2e0();
    void f5000f0(int a1);
    void f504ce0(int a1, int a2);
    void f505970(int a1, int a2);
    void f5059a0(int a1, float a2);
    void f51ab30(int a1, int a2, int a3, int a4);
    int polymorph_table_clear();
    int f52c720(int a1);
};

struct Open {
    char * f4fe5b0(char *a1);
    void * f4fe6e0(char *a1);
};

struct Page {
    unsigned short *pix;   
    int w;   
    int h;   
    int pitch;   
    unsigned short *pal;   
    unsigned flags;   

    int f43b500(char *a1);
    int f4a2420(char *a1);
};

struct Pages {
    int graphic_load_page_lbm(char *a1);
    lom_iptr graphic_get_page(int a1);
};

struct __attribute__((aligned(8))) Prog {
    int a;   
    char lom_gap_0[4]; int b;   
    char lom_gap_1[4]; int cap;   
    int pos;   
    int mode;   

    void f4875f0();
    void f487610(int a1);
    void f487650(int a1);
    void f4876b0();
    void f4876c0(int a1);
    void * operator_new(unsigned a1);
};

struct Sc512 {
    unsigned char pad000[544];
    unsigned char pad220[88];
    int f278;

    void f512350(int a1, int a2);
    int tri_draw_textured_lit(int a1, void * a2, void * a3, void * a4, int a5);
    int int_(int a1, int a2, int a3);
};

struct Scen {
    unsigned fl;   

    Scen * scenario_flags_ctor();
    int scenario_flags_reset();
    int scenario_flags_read(void *a1);
    int scenario_flags_write(void *a1);
    int scenario_flags_set(int a1, int a2);
    int scenario_flags_get(int a1, unsigned *a2);
    int f4c9070(int a1);
    int f4c9090(int a1);
};

struct SelEnt {
    int cls;   
    int f08;   
    int f0c;   
    int f10;   
    unsigned char pad014[8];
    int f1c;   
    int f20;   
    int f24;   
    int id;   
    unsigned char pad02c[4];
    unsigned flags;   
    unsigned char pad034[8];
    Entity *next;   
    EntityTable *table;   
    Entity *city_army;   
    int owner;   
    unsigned char pad04c[10];
    short f56;   

    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void on_place();
    virtual int write(void *a1);
    virtual int read(void *a1);
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual Entity * get_link();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    void f415170(void *a1, int a2);
    int f420890(int a1);
    int f421880(int a1);
    int f51c170();
    int go(int a1);
    void * g();
    int c();
};

struct Self23 {
    int f43bb30(int a1, int a2, int a3);
    int go(int a1, int a2, int a3);
};

struct Self29 {
    int f43d000(void * a1);
    int go(void *a1);
    void c(void *a1);
};

struct Self30 {
    int class_id;   
    int f08;   
    int f0c;   
    int f10;   
    unsigned char pad014[8];
    int location;   
    int f20;   
    int f24;   
    int id;   
    unsigned char pad02c[4];
    unsigned flags;   
    unsigned char pad034[8];
    Entity *next;   
    EntityTable *table;   
    Entity *city_army;   
    int owner;   

    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void on_place();
    virtual int write(void *a1);
    virtual int read(void *a1);
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual Entity * get_link();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    int f43d1a0(int a1);
    int go(int a1);
    int c(int a1);
};

struct State {
    unsigned char pad000[143468];
    short b[10];   
    short a[10];   

    int g3b_4604f0();   
    int f4eede0(char *a1);
};

struct WorldObj {
    unsigned char pad000[44];
    int f2c;   

    void f4f6760(float *a1);
    int f();
};

struct WorldObj_2 {
    int track_vis;   
    int f08;   
    int f0c;   
    int f10;   
    int wrap;   
    int *neighbours;   
    int location;   
    int f20;   
    int f24;   
    int id;   
    unsigned char pad02c[4];
    unsigned flags;   
    unsigned char pad034[8];
    Entity *next;   
    EntityTable *table;   
    Entity *city_army;   
    int owner;   
    unsigned char pad04c[8];
    void *cells;   
    int cells_count;   
    int cw;   
    int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    unsigned char pad0a8[8];
    int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    unsigned char tiledefs[40];   
    char pmap_tail[1852];   

    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void on_place();
    virtual int write(void *a1);
    virtual int read(void *a1);
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual Entity * get_link();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    int f4a5ed0(int a1, int a2, int a3);
    void f4a9d10(int a1);
    int go(int a1);
    int c(int a1);
};

struct WorldObj_3 {
    int f4a0ca0(int a1, int a2);
};

struct Bits_2 {
    int *data;
    int cnt;
    int f4bee50(int n);
    int f4beef0(int k);
    void f4bef40(int a);
    int f4befb0(int i);
    int bitset_write(void *fp);
    int bitset_read(void *fp);
};

struct G1DS10 {
    unsigned char pad00[28];
    char lom_gap_0[20]; Item *head;
    void f428ba0(GameScript *vm, unsigned tag, lom_iptr p);
};

struct G1DS6 {
    void f428860(GameScript *vm, unsigned tag, lom_svpay p);
};

struct G1DS7 {
    unsigned char pad00[28];
    char lom_gap_0[20]; Item *head;
    void f428a30(GameScript *vm, unsigned tag, lom_iptr p);
};

struct G1DS8 {
    unsigned char pad00[28];
    char lom_gap_0[20]; Item *head;
    void f428ad0(GameScript *vm, unsigned tag, lom_iptr p);
};

struct G1DS9 {
    unsigned char pad00[28];
    char lom_gap_0[20]; Item *head;
    void f428b40(GameScript *vm, unsigned tag, lom_iptr p);
};

struct G2eU {
    unsigned char pad00[72];
    char lom_gap_0[72]; EntR *grp;
    void f448f50(int a);
};

struct __attribute__((aligned(8))) G3DDir {
    unsigned char pad00[88];
    char lom_gap_0[4]; float x;
    float y;
    float z;
    void set(float a, float b, float c);   
};

struct G3DLt {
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
    unsigned char pad04[80];
    int f54;
    unsigned char pad58[12];
    int f64;
    unsigned char pad68[16];
    int f78;
    void set(float s);   
};

struct G3FLt {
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
    unsigned char pad04[68];
    float f48;
    unsigned char pad4c[88];
    float fa4;
    unsigned char pada8[16];
    float fb8;
    float fbc;
    unsigned char padc0[8];
    float fc8;
    float fcc;
    unsigned char padd0[16];
    float fe0;
    void rot(float a);   
};

struct G3FLtC {
    unsigned char pad004[72];
    float f4c;
    unsigned char pad050[148];
    float fe4;
    unsigned char pad0e8[4];
    float fec;
    unsigned char pad0f0[8];
    int ff8;
    unsigned char pad0fc[8];
    float f104;
    unsigned char pad108[4];
    float f10c;
    unsigned char pad110[16];
    int f120;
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
    void rot(float a);   
};

struct G3KGrid {
    void f468320(int a, int b, int c, int d, int e, int f, int g);
    int f4a73e0(int, int, int);
    int f4ede30(int, int);
};

struct G3USub {
    int x;
    int y;
    int w;
    int h;
    int id;
    int crop_draw(Surf *src, int px, int py, int a4, int a5);
    int crop_clipped_bounds(int *r, int px, int py);
    int crop_rect(int *r, int px, int py);
    unsigned f493a70();
};

struct G5Gs84 {
    void f481820(int a);
};

struct __attribute__((aligned(8))) G5GsAA {
    unsigned char base_GameState[143564];
    void f484f40(GameScript *vm, unsigned tag, lom_svpay p);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G5GsAQ {
    unsigned char base_GameState[143564];
    void f4896e0(int a, int b);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G5GsAR {
    unsigned char base_GameState[143564];
    int f489710(int);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G5GsY {
    unsigned char base_GameState[143564];
    void f484dc0(int);
char lom_gap_0[25380]; };

struct G5Tab {
    int cap;
    int n;
    int *arr;
    void f486d30(int);
};

struct G5Tab2 {
    int cap;
    int n;
    int *arr;
    int f486d90(int);
};

struct G8Ax {
    int cap;
    int cnt;
    G8Qe *data;
    void f4c3de0(int id, int st);
};

struct GS2 {
    unsigned char base_GameState[143564];
    static void __stdcall f4f0780(OhcFx *p);
};

struct Game_2 {
    unsigned char base_GameState[143564];
    void f488660(short lvl, int flag);
};

struct Group {
    unsigned char pad00[1508];
    unsigned char bk[160];
    void lst_find_member(G6It *key, int *pb, int *pp, char *p5, char *p4);
    int lst_add_to_group(G6It *item, int idx);
    int lst_remove_member(G6It *key);
    void lst_clear_groups();
    int lst_group_formation_done(int a);
    void lst_enum_group_armies(int id, unsigned tag, lom_svpay p, GameScript *vm);
    int f498830(int a);
    int f498880(int idx);
    int f498aa0(int b, int a);
};

struct Hook {
    static void __stdcall lightning_set_data(GameScript *vm, int a);
    static void __stdcall lightning_get_data(GameScript *vm, int a);
};

struct Net_4 {
    unsigned char pad00[19244];
    SNet *o;
    int f4b30;
    int f4b4560();
    void net_clear_messages();
    int net_open(int a);
    int net_close();
    int net_request_leader(int a);
    int net_count_players_with_leader();
};

struct Obj {
    int f46bfc0();
    int f46c1f0();
    void f46c3f0(int *s, int x, int y);
};

struct Scr {
    void *h;
    void f4c97c0();
    void f4c97d0();
    int f4c9810();
    int script_window_open(void *inst, void *parent);
    void script_window_destroy();
    void script_window_hide();
    void script_window_clear_list();
    int script_window_save_list(char *s);
};

struct Sel {
    int state;
    unsigned char pad004[740];
    int f2e8;
    unsigned char pad2ec[276];
    int f52c720(int v);
    int sel_get_current_city_id();
    int sel_get_current_building_id();
    int sel_get_current_army_id();
    int f52d160();
    int sel_get_current_unit_mask();
    int f52d1d0();
    int f52d6f0(int v);
    void f530500();
};

struct Sliders {
    static Slider * __stdcall graphic_get_slider(int id);
};

struct SlotS {
    int w[19];
    int unit_permanent_polymorph(int def);
    struct G1CLinkT * f529140();
    int f52b110();
    int f52b210();
};

struct SpRec {
    unsigned char pad00[12];
    int kind;
    unsigned char pad10[56];
    int f48;
    void f4efeb0();
};

struct SpellDef {
    static void __stdcall f4f1310(GameScript *vm, int field);
    static void __stdcall f4f1330(GameScript *vm, int field);
};

struct Vec {
    int cap;
    int cnt;
    int *data;
    int sound_queue_add(char *s);
};

struct VmObj {
    unsigned char pad00[736];
    float ang;
    int idx;
    void f4a6400(float a);
};

struct VmObj_10 {
    static void __stdcall f(GameScript *vm, int a);   
};

struct VmObj_11 {
    int n;
    int cap;
    Ui_5d2d10 *arr;
    int f(W4c5Sd *o);   
};

struct VmObj_12 {
    void f4bde30();
};

struct VmObj_13 {
    void f4bf000(GameScript *vm, unsigned tag, lom_svpay p);
};

struct VmObj_14 {
    int player_sum_initiates();
};

struct VmObj_15 {
    static void __stdcall graphic_get_bargraph(int a);
};

struct VmObj_16 {
    int lst_group_army_count(int a);
};

struct VmObj_17 {
    static void * __stdcall graphic_get_container(int id);
};

struct VmObj_18 {
    static int * __stdcall graphic_get_remap(int id);
};

struct VmObj_19 {
    void lst_group_into_formation(int a, int b, int c, int d, int e);
};

struct VmObj_2 {
    static void __stdcall f410cf0(GameScript *vm, int id);
};

struct VmObj_3 {
    static void __stdcall f410d10(GameScript *vm, int a);
};

struct VmObj_4 {
    static void __stdcall f410d30(GameScript *vm, int a);
};

struct VmObj_5 {
    static void __stdcall f410d50(GameScript *vm, int a);
};

struct VmObj_6 {
    void f(int a, int b);   
};

struct VmObj_7 {
    void f(int a, int b);   
};

struct VmObj_8 {
    unsigned char pad00[18476];
    void make(W4c4Ms *m);   
};

struct VmObj_9 {
    static void __stdcall f(GameScript *vm, int a);   
};

struct B10bSo {
    void *field000;
    int mg;
    void *src;
    int field00c;
    int field010;
    int tot;
    int flags;
    int field01c;
    int tag;
    int pay;
    int cur;
    unsigned char pad02c[16];
    int f3c;
    int f40;
    unsigned char f44;
    unsigned char pad045[3];
    int f48;
    int f4c;
    int f50;
    void f430730(Surf *, int, int);
    void f46bad0(Surf *, int, int);
};

struct B4888 {
    unsigned char base000[1704];
    union {
        int field6a8;
        char b6a8;
    };
    unsigned char pad6ac[1496];
    union {
        int fieldc84;
        char bc84;
    };
    unsigned char padc88[15124];
    int f479c;
    int f47a0;
    int f47a4;
    int f47a8;
    int f47ac;
    unsigned char pad47b0[2108];
    int field4fec;
    int field4ff0;
    unsigned char pad4ff4[123096];
    int f45c7b0();
    unsigned f481b40();
    void f484aa0(int, int);
    int f488540();
    int f4885e0();
    void f4b8e20(int);
};

struct B4bbcc0 {
    void f4bbcc0(int, int);
};

struct Blit {
    int field000;
    int cap;
    int area;
    int over;
    int *rects;
    int f14;
    int f18;
    int f1c;
    int f20;
    int dirty_region_add_rect(int, int, int, int);
    int f476e10(Blit *);
    int f476fb0(int, int, int, int);
    int f477010(int, int, int, int);
};

struct Bmp {
    char *bits;
    int field004;
    char lom_gap_0[4]; int field008;
    char lom_gap_1[4]; int stride;
    char lom_gap_2[4]; int field010;
    char lom_gap_3[4]; unsigned flags;
    void surface_allocate(int, int, int);
};

struct Box {
    void * widget_get_rect(void *);
};

struct D1Bf {
    unsigned mask;
    unsigned field004;
    unsigned field008;
};

struct D1Dd {
    virtual long __stdcall v0();
    virtual long __stdcall v1();
    virtual long __stdcall v2();
    virtual long __stdcall v3();
    virtual long __stdcall v4();
    virtual long __stdcall v5();
    virtual long __stdcall v6(void *, void **, void *);
};

struct Gfx {
    unsigned char pad000[444];
    int f1bc;
    int f46a050(int);
    void display_present_back_buffer();
    void * display_lock_back_buffer();
    void display_unlock_back_buffer(int *);
    void f500650(int, int, int, int);
    int f503790(int, int, int);
    int f504740(unsigned short);
    int f504b20();
    int f504ce0(int, int);
    int f51a850();
};

struct D1Gfx : Gfx {
    void f476c20();
};

struct __attribute__((aligned(8))) D1Snd {
    unsigned char base000[5048];
    char sound_find_free_channel();
    int f478a70(int);
    void sound_release_slot(int *, void **);
char lom_gap_0[472]; };

struct Imp {
    int field000;
    int field004;
    S12Tsp **arr;
    int field00c;
    int field010;
    unsigned char pad014[4];
    int hi;
    unsigned char pad01c[8];
    int lo;
    unsigned char pad028[8];
    int field030;
    int field034;
    int field038;
    int f3c;
    int field040;
    int field044;
    int field048;
    int field04c;
    unsigned char pad050[12];
    int field05c;
    int field060;
    unsigned char pad064[12];
    int field070;
    unsigned char pad074[28];
    int field090;
    int f94;
    unsigned char pad098[24];
    unsigned field0b0;
    unsigned field0b4;
    unsigned field0b8;
    int field0bc;
    int field0c0;
    int field0c4;
    int field0c8;
    unsigned char pad0cc[28];
    int field0e8;
    int field0ec;
    int field0f0;
    unsigned char pad0f4[32];
    int field114;
    int f118;
    unsigned char pad11c[48];
    int field14c;
    int f150;
    unsigned char pad154[16];
    int field164;
    int field168;
    int field16c;
    S12Sub2 *field170;
    int f174;
    unsigned field178;
    unsigned char pad17c[4];
    int field180;
    int field184;
    int field188;
    int field18c;
    int field190;
    int field194;
    int field198;
    unsigned char pad19c[40];
    int f4552b0(int);
    void f455540(int *, int);
    int cursor_drag_box_active();
    void f471950();
    int cursor_set_position(int, int);
    void f472700(int, int, int);
    void cursor_set_type(int);
    int f4727b0(unsigned char *);
    int drag_box_start();
    int drag_box_stop();
    int drag_box_rect_pointer();
    int f472df0(int, int);
    void f473870(int);
};

struct D1UiP {
    void f473790(int, int, char *, int, int);
};

struct D2Ra4 {
    unsigned char pad000[1664];
    int f680;
    G6Dds *field684[1];
    unsigned char pad688[72];
    unsigned short *cache;
    int cap;
    int used;
    void display_create_offscreen_surface(int, int, int, int);
    int gfx_fit_surface(int, int, int, int);
};

struct D2Sc {
    virtual int __stdcall v0();
    virtual int __stdcall v1();
    virtual int __stdcall v2();
    virtual int __stdcall v3();
    virtual int __stdcall v4();
    virtual int __stdcall v5();
    virtual int __stdcall v6();
    virtual int __stdcall v7();
    virtual int __stdcall v8();
    virtual int __stdcall v9();
    virtual int __stdcall v10();
    virtual int __stdcall v11();
    virtual int __stdcall v12();
    virtual int __stdcall v13();
    virtual int __stdcall v14();
    virtual int __stdcall v15();
    virtual int __stdcall v16();
    virtual int __stdcall v17();
    virtual int __stdcall v18();
    virtual int __stdcall v19();
    virtual int __stdcall v20();
    virtual int __stdcall v21();
    virtual int __stdcall v22();
    virtual int __stdcall v23();
    virtual int __stdcall v24();
    virtual int __stdcall v25(int, int *, int, int);
    virtual int __stdcall v26();
    virtual int __stdcall v27();
    virtual int __stdcall v28();
    virtual int __stdcall v29();
    virtual int __stdcall v30();
    virtual int __stdcall v31();
    virtual int __stdcall v32(int);
};

struct __attribute__((aligned(8))) D2Scr {
    unsigned char pad000[4];
    char lom_gap_0[4]; int dir;
    unsigned char pad008[412];
    int px;
    int py;
    unsigned char pad1ac[12];
    int f1b8;
    int f1bc;
    int f1c0;
    int f1c4;
    int f1c8;
    int f1cc;
    int f1d0;
    int f1d4;
    int f1d8;
    int sx;
    int sy;
    int f1e4;
    int f1e8;
    int f1ec;
    int f1f0;
    unsigned char pad1f4[8];
    int f1fc;
    int f200;
    int f204;
    int f208;
    int f20c;
    unsigned char pad210[4];
    int lock;
    void f5195c0(char);
};

struct D2Sm2 {
    int rect[9];
    int surf;
    int field028[17];
};

struct D2Sq {
    D2Sm *field000;
    int field004;
    void *buf;
    short pal[256];
    int field20c;
    int field210;
    int field214;
    int field218;
    int field21c;
    int field220;
    int field224;
    void f530f00();
    int f531120(char *, int);
    void f531930();
    void f5319b0(int, int, int);
};

struct __attribute__((aligned(8))) G2aSlot431160 {
    char field000[76];
    int f529140();
char lom_gap_0[44]; };

struct __attribute__((aligned(8))) D2Un2 {
    unsigned char pad000[72];
    char lom_gap_0[72]; int field048;
    char lom_gap_1[4]; int field04c;
    char lom_gap_2[4]; int field050;
    char lom_gap_3[4]; unsigned char pad054[112];
    char lom_gap_4[104]; unsigned char sl[1140];
    void *f431160(int);
char lom_gap_5[660]; };

struct D3Ui47b920 {
    unsigned char pad000[440];
    int f1b8;
    unsigned char pad1bc[176];
    void *hwnd;
    unsigned char pad270[10620];
    int f2bec;
    unsigned char pad2bf0[496];
    int f2de0;
    unsigned char pad2de4[24];
    int f2dfc;
    unsigned char pad2e00[131324];
    unsigned char f22efc;
    unsigned char pad22efd[935];
    int idx;
    unsigned char pad232a8[4];
    char rec[1];
    unsigned char pad232ad[3];
    unsigned char pad232b0[8532];
    int f25404;
    unsigned char pad25408[21136];
    int f2a698;
    int f500bf0(int, int);
};

struct D4Ds {
    short *buf;
    int field004;
    char lom_gap_0[4]; int field008;
    char lom_gap_1[4]; int field00c;
    void f495640(void *, int, int, short, int, int, int);
};

struct D4Rm {
    int f489b50(int);
};

struct D4Surf : SurfRec {
    void f494a50(int, int, int, int, int);
    void f494e60(int, int, int, int, int);
};

struct D4Zs {
    char *next_in;
    int avail_in;
    int field008;
    char *next_out;
    int avail_out;
    unsigned char pad014[12];
    int field020;
    int field024;
};

struct D5Msg {
    int hwnd;
    int message;
    int wp;
    int lp;
    int time;
    int px;
    int py;
};

struct D5SmkH {
    int field000;
    int field004;
    void *buf;
    unsigned char pad00c[536];
    int field224;
    unsigned field228;
    int *field22c;
    int field230;
    void f531030();
};

struct G1DLink {
    unsigned char pad000[28];
    int field01c;
    unsigned char pad020[8];
    int field028;
    unsigned char pad02c[34];
    short field04e;
    void *recs;
    unsigned char pad054[4];
    void *field058;
    int field05c;
    void f50cb40(void *);
};

struct __attribute__((aligned(8))) G2Rec430460 {
    int field000;
    char lom_gap_0[4]; int field004;
    char lom_gap_1[4]; int field008;
    char lom_gap_2[4]; int rc;
    char lom_gap_3[4]; int field010;
    int field014;
    int field018;
    int r1c;
    int field020;
    char lom_gap_4[4]; int field024;
    G2Rec430460 * f430460(void *);
};

struct G2rE {
    unsigned char base000[40];
    int field028;
    int stamp;
    unsigned char pad030[28];
    unsigned f50ce50(int);
    int f50cf40();
    void f50cff0();
};

struct __attribute__((aligned(8))) G2sSurf {
    unsigned char pad000[1668];
    char lom_gap_0[228]; int surf;
    int f43b7b0(void * );
};

struct __attribute__((aligned(8))) G3CImpKey10 {
    int id;
    char lom_gap_0[4]; int id_004;
    int f46ba90();
    int f46bab0();
    int remap_bounds(int *, int, int);
};

struct G3JHub {
    void display_restore_primary();
};

struct G3MEnt {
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
    virtual int side();
    unsigned char pad004[24];
    int location;
    unsigned char pad020[46];
    short field04e;
    Slot *slots;
    unsigned char pad054[4];
    int field058;
    int f50cc20();
};

struct __attribute__((aligned(8))) G3NTick {
    int field000;
    int field004;
    unsigned char pad008[4];
    int field00c;
    unsigned char pad010[1164];
    char lom_gap_0[4]; int f49c;
    char lom_gap_1[4]; int f4a0;
    char lom_gap_2[4]; unsigned char pad4a4[8];
    char lom_gap_3[8]; unsigned char arr[12];
    char lom_gap_4[12]; unsigned char pad4b8[288];
    char lom_gap_5[288]; unsigned char cur2[8];
    char lom_gap_6[8]; int field5e0;
    void f462d70(int);
    void f462e50(int);
};

struct G3SResB {
    int kind;
    G3USub *sub;
    int graphic_width();
    int graphic_height();
    int graphic_bounds(void *, int, int);
    unsigned f493520();
    void f4935a0(int);
    void graphic_draw(int *, int, int, int, int);
};

struct G5Cell2 {
    signed char * net_option_at(int);
};

struct G5CellB {
    int f4b1e40(int);
};

struct G5CellP {
    void f489960();
};

struct __attribute__((aligned(8))) G5Gs11 {
    unsigned char base000[143564];
    int f481c20(int *);
    int f481e40(int *);
    void f482800(char *);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G5GsAL {
    unsigned char base000[143564];
    int f488610();
char lom_gap_0[25380]; };

struct G5GsAT {
    unsigned char base000[620];
    void *hwnd;
    void *hdlg;
    void *haccel;
    unsigned char pad278[5760];
    int field18f8;
    unsigned char pad18fc[4];
    int field1900;
    unsigned char pad1904[976];
    unsigned char smkh[4];
    int smkOn;
    unsigned char pad1cdc[135640];
    unsigned field22eb4;
    int *field22eb8;
    unsigned char pad22ebc[8];
    unsigned field22ec4;
    int field22ec8;
    unsigned char pad22ecc[4];
    int field22ed0;
    int field22ed4;
    int field22ed8;
    unsigned char pad22edc[964];
    int sel;
    unsigned char pad232a4[744];
    int kind[1];
    unsigned char pad23590[7612];
    int field2534c;
    unsigned char pad25350[728];
    int field25628;
    unsigned deadline;
    unsigned char pad25630[424];
    int slots[4][50];
    unsigned char pad25af8[17156];
    int f29dfc;
    unsigned char pad29e00[112];
    unsigned char field29e70[2108];
    unsigned char pad2a6ac[142576];
    int f4d39c;
    int f489ff0();
    void f4fe030();
    void f4fe1b0();
};

struct __attribute__((aligned(8))) G5GsAV {
    unsigned char base000[19912];
    char lom_gap_0[11596]; int field4dc8;
    unsigned char pad4dcc[123648];
    int f51ba70();
char lom_gap_1[13784]; };

struct __attribute__((aligned(8))) G5GsC {
    unsigned char base000[143564];
    int f483ed0();
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G5GsK {
    unsigned char base000[143564];
    void f483cd0();
    void f483cf0();
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G5GsO {
    unsigned char base000[143564];
    int f483d30(int, int);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G5GsP {
    unsigned char base000[143564];
    int f483f30(int *);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G5GsQ {
    unsigned char base000[143564];
    int f484090(void * );
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G5GsR {
    unsigned char base000[143564];
    int f484220();
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G5GsW {
    unsigned char base000[143564];
    int f484a20(char *);
char lom_gap_0[25380]; };

struct G5NetR {
    int net_count_active_computers();
};

struct G5Obj1 {
    void f4f5f40();
};

struct G5Obj2 {
    void *head;
    void polymorph_table_clear();
};

struct G5Obj3 {
    int f4b1e60(void *, void *, int);
};

struct G5PkD {
    int f48a680();
};

struct G5PkL {
    void f48c9e0();
    unsigned f48cb80();
    int f48cbf0(int);
};

struct G5PlC {
    void player_set_controller(int);
};

struct G5XferB {
    unsigned char pad000[16];
    int field010;
    char field014[19224];
    SNet *net;
    char * f4b9570(unsigned char, short);
    int f4b9610(void * );
};

struct G5XferD {
    int net_send_file_compressed(int, int, int);
};

struct G5XferE {
    unsigned char pad000[8];
    Prog *prog;
    unsigned char pad00c[19232];
    Net *net;
    void f4b7760(int, char, int);
};

struct G8Cq {
    int f0;
    unsigned char pad004[216];
    int run;
    unsigned char pad0e0[484];
    int f2c4;
    void f4b8ba0(G5Pk7 *);
};

struct Game_3 {
    unsigned char pad000[20584];
    unsigned char pl[120896];
    void f487ed0(int, int);
};

struct Grid {
    unsigned char pad000[64];
    int field040;
    int field044;
    int f45a410(int *, int *);
    int f45a830(int *, int *);
    int f45ac40();
};

struct Imp_2 {
    virtual void va();
    virtual void vb();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(int, int, void *);
    virtual void v6(int, int);
    unsigned char pad004[48];
    unsigned fl;
    void *field038;
    char field03c[4];
    unsigned char *field040;
    unsigned char pad044[8];
    float field04c;
    unsigned char pad050[4];
    int field054;
    void *field058;
    int i5c;
    int field060;
    int field064;
    unsigned char pad068[4];
    int i6c;
    void f4f2da0();
    void f4f3130();
    void f4f3240(lom_iptr, int);
    int f4f34c0();
    int f4f3550();
    int imp_sprite_play_once();
    int imp_sprite_play_chain();
};

struct Lnk {
    Lnk *next;
    void dialog_close(int);
};

struct Name {
    int size;
    int flags;
    char *shortName;
    char *longName;
};

struct Net_2 {
    unsigned char base000[40];
    char cs[24];
    int field040;
    unsigned char pad044[40];
    unsigned char field06c[160];
    int *field10c;
    int field110;
    int field114;
    void f4372e0();
    void ai_add_best_eta_attack_request(int, int, int, int);
    void ai_add_closest_army_request(lom_iptr, int, int, int, int, int);
    int f4378f0();
};
