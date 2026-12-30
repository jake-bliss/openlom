#pragma once
struct G7Zz {
    char p[0x18];
    char lom_gap_0[8]; int w18;
    char lom_gap_1[4]; char q[0xc0 - 0x1c];
    char lom_gap_2[92]; int c0; int  c4;
    int *c8;
    int cc;
    void map_path_init();
    void map_path_free();
    int f4b13a0(int i);
    int f4a51c0(int x, int y) __asm__("__ZN3Map9loc_indexEii");
    int army_compute_path(ArmyC *a, int *p);
    int f4b1260(int *p, int x, int y);
};
