#pragma once

struct __attribute__((aligned(8))) Base44c {
    int d[17];
    Base44c *copy(const Base44c *s);  
char lom_gap_0[68]; };

struct __attribute__((aligned(8))) Bits {
    unsigned char * data;
    int size;
    void path_pool_release_path(int *p);
    void path_pool_next_step(int *, int);
    void set(int i, unsigned char v);  
    int bit3(int i);  
    void f4279a0(int idx);
    void path_pool_alloc(int a);
    Bits();
    ~Bits();
};

struct Bits_3 {
    unsigned char * p;
    int low3(int i);  
};
