struct E1RL {
    int n;
    int p4;
    int p8;
    int pc;
    int *items;
    void dirty_region_sort();
};
struct G10Ev {
    unsigned char pad000[164];
    int a4;
    int a8;
    void f4f0f60();
};
struct G12Ft {
    int off;
    int type;
};
struct G12R7 {
    unsigned char f0;
    unsigned char pad001[3];
    int f4;
    int f8;
    int fc;
    int f10;
    int f14;
    int f18;
    void f4a1de0();
};
struct __attribute__((aligned(8))) G12Rec {
    unsigned char pad000[28];
    char lom_gap_0[28]; int f1c;
    char lom_gap_1[4]; unsigned char pad020[324];
    char lom_gap_2[68]; int f164;
    unsigned char pad168[528];
    int f378;
    unsigned char pad37c[4];
    int cnt[16];
    unsigned char pad3c0[40];
    int f5251f0(int);
};
struct __attribute__((aligned(8))) G12Z8 {
    int f00;
    char lom_gap_0[4]; int f04;
    char lom_gap_1[4]; int f08;
    char lom_gap_2[4]; unsigned char pad00c[548];
    char lom_gap_3[12]; int f230;
    int script_cipher_descramble(unsigned char *, int);
};
struct G1CNodeB {
    int w[16];
    char lom_gap_0[64]; G1CNodeB *next;
    int idx;
    int discover_alarm_node_read(int *);
};
struct G2BA {
    int cnt;
    int cap;
    int *data;
    int ord[15];
    int f48;
    int f4c;
    int f4384c0(int, int, int, int *);
};
struct G2dRec {
    lom_iptr vt;
    int kind;
    char lom_gap_0[4]; int f8;
    char lom_gap_1[4]; int fc;
    char lom_gap_2[4]; int f10;
    int f44b660(void *);
};
struct G2dK0 : G2dRec {
    int f14;
    char lom_gap_0[4]; int f18;
    char lom_gap_1[4]; int f1c;
    char lom_gap_2[4]; int f20;
    char lom_gap_3[4]; int f24;
    int f44b810(void *);
};
struct G2dK1 : G2dRec {
    int f44b920(void *);
};
struct G2dK3 : G2dRec {
    int cnt[6];
    char lom_gap_0[24]; Node *head[6];
    int ncols;
    int f44bbc0(void *);
};
struct G2dMod {
    int p[9];
    G2dMod *next;
    void f453a50();
};
struct G4CB0 {
    int a;
    unsigned char pad004[100];
    int f68;
    int f6c;
    int f70;
    int f74;
    int f78;
    G4CB0 * f47b500();
};
struct G4CB5 {
    int a;
    int e[6][5];
    int f7c;
    int f80;
    void edit_input_enable();
};
