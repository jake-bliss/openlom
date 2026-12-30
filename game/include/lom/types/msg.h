#pragma once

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
};

struct MvPl {
    unsigned char pad0[5592];
    unsigned char f15d8;
    unsigned char pad15d9[1675];
    void f4bb100(void * a);
};

struct __attribute__((aligned(8))) NodeA_2 {
    int w[16];
    NodeA_2 * next;
    int idx;
    int f40d3b0(int *fp);
    int f40d4a0(int *fp);
    NodeA_2();
    ~NodeA_2();
    static void *operator new(__SIZE_TYPE__ n);
    static void operator delete(void *p);
};

struct NodeC {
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
    void champion_brain_run(GameScript *vm, EntR *a, int k);
    int champion_brain_locate_owner(Entity **out, int *idx);
    NodeC();
    NodeC(const NodeC &o);
    ~NodeC();
    static void *operator new(__SIZE_TYPE__ n);
    static void operator delete(void *p);
};

struct __attribute__((aligned(8))) NodeT {
    unsigned char pad0[20];
    char lom_gap_0[4]; NodeT * next;
    NodeT();
};

struct __attribute__((aligned(8))) Obj40 {
    ~Obj40(); virtual void scalar_dtor_slot(unsigned);
    char b[60];
    void imp_player_set_imp(void *item);
    Obj40(void *item);
    static void *operator new(__SIZE_TYPE__ n);
    Obj40();
char lom_gap_0[60]; };

struct Obj579008 {
    void fn_43be40();
};
