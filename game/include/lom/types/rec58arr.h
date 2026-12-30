#pragma once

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
    static void *operator new[](__SIZE_TYPE__ n);
    static void operator delete[](void *p);
};

struct RegB {
    void reg(int *c);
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
