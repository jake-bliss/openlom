#pragma once

struct Cam {
    unsigned char pad004[160];
    int fa4;
    unsigned char pad0a8[16];
    float fb8;
    float fbc;
    unsigned char pad0c0[8];
    float fc8;
    float fcc;
    unsigned char pad0d0[16];
    int fe0;
    float fe4;
    unsigned char pad0e8[4];
    float fec;
    unsigned char pad0f0[8];
    int ff8;
    unsigned char pad0fc[8];
    float f104;
    unsigned char pad108[4];
    float f10c;
    unsigned char pad110[16];
    int f120;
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
    virtual void upd();
    void rot(float a, float b);   
};

struct Cm3 {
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
    virtual void upd();
    void set(int a, int b, int c);   
};

struct Cm4 {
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
    virtual void upd();
    unsigned char pad04[4];
    int a;
    int b;
    int c;
    int d;
    int a_18;
    int b_1c;
    int c_20;
    int d_24;
    void set(int a, int b, int c, int d);   
    void set_469f40(int a, int b, int c, int d);   
};

struct Cq421 {
    char *a0;
    int a4;
    int a8;
    int ac;
    unsigned char dflt[412];
    G9Sc *arr;
    int cnt;
    int f1b4;
    int f1b8;
    char cs[24];
    void region_map_reset();
    void region_map_clear_all_tallies();
    void region_map_free();
    unsigned region_map_id_at_cell(int i);
    int region_map_id_at_xy(int a, int b);
    int * region_map_get_region(int id);
    int region_map_alloc(int w, int h);
    void region_map_mark_border_line(int a, int b, int c, int d);
    int f4c60f0(int pos, int dir);
    int region_map_wrapped_neighbor(int pos, int dir);
    int region_map_alloc_work_queue();
    void region_map_free_work_queue();
    int region_map_flood_region_id(int *q, char tag);
    int region_map_flood_land_label(int pos, short tag);
    int region_map_flood_water_label(int pos, short tag);
    void region_map_label_connectivity();
    int region_map_write(void *fp);
    void region_map_clear_cells();
};

struct Ctls {
    static int * __stdcall graphic_get_button(int a);
    static W4b3Edit * __stdcall graphic_get_edit_box(int id);
};

struct Ctn {
    int f0;
    G4dsSpot *items;
    int f08;
    int count_c;
    unsigned f10;
    int *f14;
    int f18;
    int f1c;
    unsigned char pad20[8];
    int rect[4];
    int f38;
    int offx;
    int offy;
    unsigned mode;
    int f48;
    int f46ba90();
    int f46bab0();
    void f46c6e0(int, int);
    int f46c700(int msg, int x, int y);
    int prev(int i);   
    int count(unsigned mask);   
    int ahead(int i);   
    int f46cab0(lom_iptr a, int b, int c);
    int hit(int x, int y);   
    int useitem(G4dsSet *v, int spot, int n);   
    int accepts(int index, int *p);   
    int compact();   
    int setqty(G4dsSet *v, int spot);   
    int setdata(G4dsSet *v, int spot);   
    void execrc(int *r, int val, int sel);   
    static int chkprop(int a);   
    int setprop(int a, int index, GameScript *vm);   
    void mark(int m);   
    int active_bits();   
    int getprop(int a, int index, GameScript *vm);   
    int moveqty(int a, int b);   
    int swapspots(int a, int b);   
};

struct D2Fe {
    int f00;
    void f530ae0(char *a, char *b, int c, lom_svpay d, GameScript *vm);
};

struct D2Gp {
    int map_loc_in_player_sight(int a, int b);
};

struct __attribute__((aligned(8))) D2Or {
    unsigned char pad00[143072];
    char lom_gap_0[828]; int x0;
    int y0;
    int x1;
    int y1;
    int on;
    void f51a860(int a, int b);
};

struct D2Zh {
    unsigned char base_G12Bt[4];
    void f52fab0(int);
};

struct D4Pl {
    unsigned char pad00[5544];
    int f15a8;
    char q[8];
    int f15b4;
    int f15b8;
    int f15bc;
    unsigned char pad15c0[1988];
    void f4bbb70(int *a, int *b);
};

struct D5Pl_2 {
    void f5116b0(GameScript *vm, ScriptValue v);
};

struct Dev {
    virtual int __stdcall m0() = 0;
    virtual int __stdcall m1() = 0;
    virtual int __stdcall m2() = 0;
    virtual int __stdcall m3() = 0;
    virtual int __stdcall m4() = 0;
    virtual int __stdcall m5() = 0;
    virtual int __stdcall m6() = 0;
    virtual int __stdcall m7(int, int, int, int *, int) = 0;
};

struct Dood2 {
    Surf *a;
    int b;
    int c;
    int d;
    int e;
    int doodad_is_valid();
    void doodad_clamp_rect();
};

struct E2Cl2 {
    int f4c13a0(int *q);
};

struct __attribute__((aligned(8))) E2Cm {
    int a0;
    char lom_gap_0[4]; int a4;
    char lom_gap_1[4]; int a8;
    int ac;
    int a10;
    int a14;
    int a18;
    int a1c;
    int a20;
    int a24;
    int a28;
    void f4bf4c0(int p, E2Cx *x);
    void f4bf640(int a);
    void f4bf760(int p);
    int f4bf800(int *out, int k);
    int diplomacy_data_get(int k, int *o);
};

struct G10Bt {
    unsigned char pad00[1676];
    char lom_gap_0[236]; G6Dds *surf;
    char q[10052];
    char lom_gap_1[524]; int w;
    int h;
    char r[131608];
    char lom_gap_2[92]; int on;
    void f504b80();
    void f504c30();
};

struct G10Fq {
    unsigned char pad00[616];
    int a;
    int b;
    unsigned char pad270[8];
    void f4fe590();
};

struct G10Fz {
    static void __stdcall f4f1b50(void *p, int i);
};

struct G10Fz_2 {
    static void __stdcall f4f1b70(GameScript *vm, int id);
};

struct G10Sf {
    unsigned char pad00[636];
    int f27c;
    unsigned char pad280[10604];
    int f2bec;
    unsigned char pad2bf0[524];
    int z;
    unsigned char pad2e00[131316];
    int f22ef4;
    int f22ef8;
    signed char f22efc;
    unsigned char pad22efd[9243];
    G5Win2 *f25318;
    unsigned char pad2531c[1119];
    char buf[100];
    unsigned char pad257df[1];
    int f257e0;
    unsigned char pad257e4[804];
    int f25b08;
    int f25b0c;
    unsigned char pad25b10[76];
    Font_2 *f25b5c;
    unsigned char pad25b60[200];
    int f25c28;
    void f500da0(int a);
    int f5043f0(int key, int mod, int up);
};

struct G10Sn {
    unsigned char pad00[620];
    unsigned hwnd;
    char q[151724];
    void f5047e0(char *, char *, int);
};

struct G10Stk {
    unsigned char pad00[276];
    char lom_gap_0[4]; int base;
    int **sp;
    int f4f55d0(int a, int b, int *out, int c);
    void f4f5660(int *out);
};

struct G10Td {
    unsigned char pad00[152984];
    char lom_gap_0[1744]; int n;
    int cap;
    G10Sl2 *tab;
    int f5004f0(int);
};

struct G11Ch {
    virtual int v0() = 0;
    virtual int v1() = 0;
    virtual int v2() = 0;
    virtual int v3() = 0;
    virtual int v4() = 0;
    virtual int v5() = 0;
    virtual int v6() = 0;
    virtual int v7() = 0;
    virtual int v8() = 0;
    virtual int v9() = 0;
    virtual int v10() = 0;
    virtual int v11() = 0;
    virtual int v12() = 0;
    virtual int v13() = 0;
    virtual int v14() = 0;
    virtual int v15() = 0;
    unsigned char pad04[24];
    char lom_gap_0[24]; int f1c;
    char lom_gap_1[4]; char q[8];
    char lom_gap_2[8]; int f28;
    char lom_gap_3[4]; unsigned char pad2c[4];
    char lom_gap_4[4]; unsigned w30;
    char lom_gap_5[4]; unsigned char pad34[20];
    char lom_gap_6[20]; int f48;
    char lom_gap_7[4]; int n4c;
    char lom_gap_8[4]; unsigned char pad50[4];
    char lom_gap_9[4]; unsigned f54;
    char lom_gap_10[4]; unsigned char pad58[108];
    char lom_gap_11[100]; unsigned char rec[76];
    char lom_gap_12[44]; unsigned char pad110[1064];
    char lom_gap_13[616]; int w538;
    G11Nd * army_find_champion_with_brain(int *);
    int f419460();
    int f51c170();
};

struct G11Ck {
    unsigned char pad00[104];
    int cur;
    int f6c;
    D2El14 *arr;
    int cnt;
    unsigned char pad78[64];
    int fb8;
    int fbc;
    int fc0;
    int fc4;
    int fc8;
    int fcc;
    int fd0;
    int fd4;
    int fd8;
    int fdc;
    Cq421 * region_map_get();
    void ai_resize_region_data();
    static G11Ch * __stdcall f51bd00(G11Ch *prev);
    static D5It * __stdcall f51bd40(int h, D5It *prev);
    int f51c100(G11Obj *o);
    int f51c9b0(int i);
    void f51cab0(Region2 *o, unsigned mask, int *a, int *b, int *c);
    void f51cb30(Region2 *o, Region2 *p, int *a, int *b, int *c);
    void f51cd20(int id);
    void f51d6b0(GameScript *vm, unsigned tag, lom_svpay payload, int arg);
};

struct __attribute__((aligned(8))) G11D {
    unsigned char pad00[184];
    char lom_gap_0[68]; int v;
    int f51d560();
    void f51d570(int v);
};

struct G11Gr2 {
    unsigned char pad00[104];
    int w[800];
    void f5080d0(int a, int b, int c);
};

struct G11Gr3 {
    unsigned char pad000[44];
    int f2c;
    int f30;
    unsigned char pad034[12];
    int f40;
    unsigned char pad044[36];
    int c[16][50];
    int a[16];
    char slots[2176];
    int owner;
    unsigned char pad15ac[20];
    int f15c0;
    unsigned char pad15c4[4];
    int f15c8;
    int f15cc;
    int f15d0;
    int f15d4;
    int f15d8;
    unsigned char pad15dc[1676];
    void fx_set_free();
    void f4bb0c0(int a);
    void f4bb0e0(int a);
    void f4bb140(void * a);
    void f4bb160(int a);
    void f4bb180();
    void f4bb460();
    int player_is_local();
    int f4bb5a0();
    int f4bb660();
    void f4bb770();
    void player_set_flag_imp(unsigned tag, lom_iptr p, int b, int a);
    void f4bbe50();
    void player_set_controller(int a);
    void f4bbf80(int a, int b, int c);
    void f4bc910();
    int player_set_bar_imps(int a, int b);
    void player_enum_historic_events(GameScript *vm, unsigned tag, lom_svpay p);
    void player_free_historic_events();
    void f4bcb00();
    void f4bcb20();
    void f4bcb40(void * a);
    int player_get_contact_count(int i);
    int player_inc_contact_count(int i);
    static int __stdcall f4bd210(void * a);
    int player_set_leader_unit_type(int i);
    void f4bdad0(int *p);
    int * player_resource_ptr(int i, int kind);
    static int __stdcall player_resource_get(int a, int b, int *out);
    static int __stdcall player_resource_set(int idx, int b, int a);
    int player_count_parties();
    int player_count_units();
    int player_unit_upkeep(int k);
    int player_net_income(int k);
    static int __stdcall f4be140(int k);
    void f4bee00();
    int f4bfd00(int a);
    int f4bfd10(int a);
    int f4bfd20(int a);
    static int __stdcall f4bfd30(int a);
    int player_highest_keep_level(int *o);
    int player_controls_faith(int k);
    void player_enum_heirs(GameScript *vm, unsigned tag, lom_svpay p);
    int player_set_heir_as_leader(lom_iptr u, int idx);
    void f4c1060(int *d);
    void f4c10e0();
    void f506e30();
    int f508150();
    int pal_build_default_light_table();
    int f512240(int);
    int f5122a0(lom_iptr);
    unsigned char * f523350(int s);
};

struct G11Gr4 {
    unsigned char pad00[104];
    int w[800];
    int f508190(int a);
};

struct G11HA {
    int v[10];
    int w[13];
    int f5c;
    int f60;
    void f49f200();
    G11HA * f49f230();
    int player_intel_read(void *fp);
    int player_intel_write(void *fp);
    int player_intel_get(int a);
    void player_intel_add_clamped(int i, int d, int lim);
    void player_intel_set_clamped(int i, int x, int lim);
    void f49f3c0(int lim);
    void player_intel_raise_to_floor(int a);
};

struct G11Hd_3 {
    unsigned char pad00[132];
    G11En *list;
    void f50a520(GameScript *vm, unsigned tag, lom_svpay p);
};

struct G11N {
    int a0;
    int a4;
    unsigned char pad08[8];
    int f10[6];
    unsigned char pad28[60];
    int f64;
    int cur;
    int n;
    unsigned char pad70[72];
    int fb8;
    int fbc;
    void f51bc40();
    void f51bc80();
    void f51bcc0();
    static G11Ob * __stdcall f51bd20(void *);
    void f51c1e0();
    void f51c220();
    void f51c260();
    void f51c2a0();
    void f51c2e0();
    void f51c320();
    void f51c440();
    void f51c480();
    static void __stdcall f51c4c0(G11Ob *o);
    void f51c540();
    void f51c5d0();
    void f51c610();
    void f51c650();
    void f51c6b0();
    void f51d200(D2Sv *out, int k);
    void f51f440(D2Fp *p);
    void f51f4f0(int c);
    void f51fe70(D2Cmd *c);
};

struct __attribute__((aligned(8))) G11Qg {
    int w[5];
    int f50a030(int, int *);
char lom_gap_0[20]; };

struct G11S {
    unsigned char pad00[7268];
    int f51c940(int c, int a);
};

struct G11S_2 {
    unsigned char pad00[7268];
    int f51c960(int b);
};

struct G11Sa {
    int f505970(int a, int b);
};

struct G11Sb_3 {
    int f5059a0(int a, float b);
};

struct G11Sc_2 {
    int f5059d0(int a, int *out);
};

struct G11Sd {
    int f505a00(int, int *);
};

struct __attribute__((aligned(8))) G11Se {
    unsigned char pad00[143460];
    char lom_gap_0[856]; int v;
    int f505a30(float);
};

struct __attribute__((aligned(8))) G11Sf {
    unsigned char pad00[143460];
    char lom_gap_0[856]; int v;
    int f505a50(int *buf);
};

struct __attribute__((aligned(8))) G11Sl {
    unsigned char pad00[16];
    char lom_gap_0[16]; int w[22];
    int f51fe20(int b, int a);
    int f51fe50(int a);
char lom_gap_1[48]; };

struct G11Vh {
    unsigned char pad00[143504];
    char lom_gap_0[896]; GameScript *vm;
    char * f505f50(unsigned *a);
};
