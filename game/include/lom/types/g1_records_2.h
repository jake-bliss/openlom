#pragma once

struct G1DNode;

struct G1DNode {
    int id, f4, f8, fc;
    unsigned f10;
    G1DNode *next;
    void art_node_run_script(int a, int b, unsigned c, int *d);
    int f42c300(int a, int b);
};

struct __attribute__((aligned(8))) G1DOwner {
    char p[0x1c];
    char lom_gap_0[28]; int f1c; char lom_gap_1[4]; int  f20;
};

struct G1DArtReg {
    lom_iptr art_type_table_get(int type);
};

struct G1DItem {
    int id, cnt, extra;
    int art_unit_can_wield(int a, int i);
    int art_unit_can_use_spell(int a, int i, int c);
};

struct G1DObj {
    ~G1DObj(); virtual void scalar_dtor_slot(unsigned);
};
