#pragma once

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
    unsigned f437680(int *u);
    int f437760();
};

struct Self {
    void f403f50(void *e);
    void move(void *, int, int, int, int, int);
};

struct Self2 {
    int f416400(int id);
};

struct Self4 {
    int f41e250(void *m);
};

struct Self6 {
    int f4208d0(int a, int b);
};

struct Self7 {
    int f420910(int a, int b);
};

struct Self8 {
    unsigned char base_Entity[76];
    int f420970();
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
    int f4223f0(void *m);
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
    int f443eb0(void * a, int b);
    int f443ed0(void * a, int b);
    void f446d50(int *out);
    void set_6c(int v);  
    void clear();
    void *get(int, int, int);
    void *walk();
    Entity *pick();
};

struct Self31 {
    void f43d1e0();
};

struct Self32 {
    int f43dcf0(int *p);
    Entity *find(int, int);
};

struct Self33 {
    void f43dd50();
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
};

struct Self47 {
    int f44ecc0(int a);
};

struct Self48 {
    int f44ecd0(int *p);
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
};

struct Self_4 {
    void f42d800(int a);
    void f42d9f0(void *o, int a, int b, int c);
    void f42d910(void *o, int a, int b, int c);
    void f4bc410();
    void f4bc430();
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
};

struct Sim {
    char b[1504];
    void f411610();
    void f411910();
    Sim();
    ~Sim();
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
    int f489b70(void *m);
    int f489a30(int *p, int pl);
};

struct SinkY {
    unsigned char pad0[171659];
    unsigned char pad29e8b[5];
    void f4f6670(int v);
};

struct Slot {
    void unit_load_slot(void *);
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

#include "sound_manager.h"

struct Sort {
    void f4ba870();
    void f4ba940();
};
