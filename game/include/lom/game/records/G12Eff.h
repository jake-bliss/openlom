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
};
struct G12UM {
    void * head;
    int polymorph_table_remove(int id);
    int *find(int);
};
