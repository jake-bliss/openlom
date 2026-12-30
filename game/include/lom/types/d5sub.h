#pragma once

struct D5Sub : G7Pq {
    unsigned char pad000[4];
    int f4;
    unsigned char pad008[4008];
    int fieldfb0;
    unsigned char padfb4[1024];
    int field13b4;
    void f4b2fb0();
    void snd_play_faith_music(int);
};

struct Dlgs {
    unsigned char pad000[152344];
    G10Fn *head;
    unsigned char pad2531c[636];
    int field25598;
    unsigned char pad2559c[4];
    void *tab;
    unsigned char pad255a4[144];
    int field25634;
    int f500050(int, int);
    G10Sl2 * f5005f0(int);
    void f500710(int, int);
    void f500780(int);
    int f505700(int);
    int f505750(int);
};

struct E1Al {
    int * dialog_item_at(int);
};
