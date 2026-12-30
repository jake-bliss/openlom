#pragma once

#include "sound_manager.h"

struct Surf_2 {
    virtual int __stdcall v0();
    virtual int __stdcall v1();
    virtual int __stdcall v2();
    virtual int __stdcall v3();
    virtual int __stdcall v4();
    virtual int __stdcall v5(int, int, int, int, int *);
    virtual void v6();
    virtual long __stdcall BltFast(int, int, void *, void *, int);
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual int __stdcall lock(void *, void *, int, int);
};

struct __attribute__((aligned(8))) T {
    unsigned char pad000[3324];
    char lom_gap_0[68]; int fieldcfc[5];
    void f4bfd40(int *);
};

struct T2 {
    unsigned char pad000[88];
    void *sub;
    void *alt;
    void * f50ed00();
};

struct T3 {
    unsigned char pad000[88];
    void *sub;
    int f511370();
};

struct T50c1a0 {
    unsigned char pad000[88];
    char lom_gap_0[88]; void *field058;
    void f50c1a0(int);
};

struct T50c3e0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    unsigned char pad004[68];
    int field048;
    void f50c3e0();
};

struct T50c980 {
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
    virtual void v15();
    virtual int v16(int *);
    unsigned char pad004[44];
    char lom_gap_0[44]; unsigned flags;
    char lom_gap_1[4]; char field034[32];
    char lom_gap_2[32]; int field054;
    unsigned f50c980();
};

struct T50cbc0 {
    char field000[78];
    char lom_gap_0[76]; short field04e;
    void *recs;
    char field054[4];
    void *field058;
    void f50cbc0();
};

struct T50d1a0 {
    unsigned char pad000[8];
    int *arr;
    void f50d1a0();
};

struct __attribute__((aligned(8))) T50d770 {
    unsigned char pad000[28];
    char lom_gap_0[28]; int field01c;
    char lom_gap_1[4]; char field020[40];
    char lom_gap_2[40]; int field048;
    char lom_gap_3[4]; char field04c[8];
    char lom_gap_4[8]; int field054;
    void f50d770();
};

struct T50d830 {
    void f50d830(void *);
};

struct __attribute__((aligned(8))) T50dd70 {
    unsigned char pad000[28];
    char lom_gap_0[28]; int field01c;
    int f50dd70(int);
};

struct T50dda0 {
    ~T50dda0(); virtual void scalar_dtor_slot(unsigned);
    int f50dda0(int);
};

struct T50de90 {
    int f50de90(int *);
};

struct T50ecc0 {
    unsigned char pad000[72];
    char lom_gap_0[72]; int field048;
    char lom_gap_1[4]; char field04c[12];
    char lom_gap_2[12]; void *field058;
    int f50ecc0();
};

struct T511390 {
    T511390 * f511390(int);
};

struct TSType {
    void f50dfd0(void * , int);
    void f50dff0(void * , int);
};

struct TSprite {
    unsigned char base000[40];
    char lom_gap_0[40]; int id;
    char lom_gap_1[4]; unsigned char pad02c[4];
    char lom_gap_2[4]; unsigned flags;
    char lom_gap_3[4]; unsigned char pad034[24];
    char lom_gap_4[24]; short s4c;
    short slot_count;
    Slot *slots;
    int ai;
    Entity *garrison;
    int saved_owner;
    int f50c7f0();
};

struct Temple {
    unsigned char base000[4];
    unsigned char pad004[68];
    int field048;
    int f50f7e0(int);
};

struct Tsp {
    unsigned char base000[48];
    unsigned flags;
    char field034[36];
    void *field058;
    void f50ca10();
};

struct UiObj {
    int field000;
    int field004;
    int field008;
    int rc;
    int field010;
    int field014;
    void f430a40(int, int);
};

struct UiObj_2 {
    unsigned char pad000[100];
    char *arr;
    int field068;
    int field06c;
    int field070;
    void f468410(int, int);
};

struct UiObj_3 {
    void f47fe30(int, int, int);
};

struct UiObj_4 {
    int cap;
    int field004;
    void *arr;
    int f50d140(void *);
};

struct UiObj_5 {
    int net_set_local_computer_name(char *, int);
};

struct UiObj_6 {
    char * graphic_get_selection_box(int);
};

struct UiObj_7 {
    void army_send_free_prisoners(int, int, int, int);
};

struct UiObj_8 {
    void f5007e0(int);
};

struct Ui_5d2d10 {
    int field000[10];
};
