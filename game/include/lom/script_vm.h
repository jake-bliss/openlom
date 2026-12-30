#pragma once
#include "fwd.h"
#include "lp64.h"

struct AllocNode;
struct D2El14;
struct D2Fp;
struct D2Sv;
struct D4Val;
struct D5It;
struct EngDialog;
struct G11Ob;
struct G1CLinkT;
struct G4dsSet;
struct G4dsSpot;
struct G5E12;
struct G6Hk;
struct G6It;
struct G7Ifc;
struct G8Qe;
struct G9Lm;
struct G9Ln;
struct G9Nm;
struct G9Pk;
struct G9Sw;
struct G9Val;
struct NameRec;
struct OhcFx;
struct ScriptArray;
struct ScriptDict;
struct ScriptDictEntry;
struct W2c1Msg;
struct W4b1_Notice;
struct W4b3Edit;
struct W4c4Lt;
struct W4c4Ms;
struct W4c5Sd;

struct ScriptValue {
    unsigned tag;
    union { int i; unsigned u; float f; void *p; char *s; };
};

struct B4111d0 {
    void f4111d0(W2c1Msg *, int);
};

struct B4237d0 {
    void army_teleport(int a);
};

struct B424990 {
    int army_split_units_to_player(int a, int b);
};

struct B44d560 {
    void f44d560();
};

struct B453ac0 {
    void view_city_to_world(int a0);
    void view_city_to_world();   
};

struct B456330_d2 {
    void f456330(int a, int b, int c);
};

struct B460de0 {
    void f460de0(int);
};

struct B460e40 {
    void f460e40(int, int);
};

struct B482230 {
    int f482230();
};

struct B483120 {
    int f483120(int s);
};

struct B486e00 {
    void f486e00(int);
};

struct B4c5ca0 {
    int f4c5ca0(int a, int b);
};

struct B4c8d40 {
    void scenario_send_select(int);
};

struct B4e3a70 {
    void f4e3a70(int);
};

struct B4fbc50 {
    void f4fbc50(int a);
};

struct B4fffc0 {
    int f4fffc0(int);
};

struct B512300 {
    void f512300(int a, int b);
};

struct B529a90 {
    void f529a90(int, int, int *, int *);
};

struct Bits_2 {
    int *data;
    int cnt;
    int f4bee50(int n);
    int f4beef0(int k);
    int f4bef40(int);
    int f4befb0(int i);
    int bitset_write(void *fp);
    int bitset_read(void *fp);
    void f4bf000(GameScript *, unsigned int, int *);
};

struct CS3 {
    int a;
    int b;
    int c;
};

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
    LOMX_D_Cq421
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
    unsigned int region_map_id_at_xy(int, int);
    G9Sc * region_map_get_region(int);
    int region_map_alloc(int w, int h);
    int region_map_mark_border_line(int, int, int, int);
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
    unsigned int f4c5ca0(int, int);
};

struct Ctls {
    char * graphic_get_button(int);
    char * graphic_get_edit_box(int);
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
    int f46cab0(void *, int, int);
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
    void f530ae0(char *, char *, unsigned int, int *, GameScript *);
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
    void f52fab0(unsigned int);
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
    void f4bdad0(SlotQ *);
};

struct D5Pl_2 {
    void f5116b0(GameScript *, unsigned int, int);
    void f5116b0(GameScript *, ScriptValue);   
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
    LOMX_D_Dood2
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
    void save_trim_temp_log(int, int);
    char * f505110(int, int);
};

struct G10Fz {
    void f4f1b50(void *, int);
};

struct G10Fz_2 {
    void f4f1b70(void *, int);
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
    void f4fe590();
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
    int f4f5660(int *);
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
    G11Ch * f51bd00(G11Ch *);
    D5It * f51bd40(int, D5It *);
    int f51c100(G11Obj *o);
    int f51c9b0(int i);
    void f51cab0(Region2 *o, unsigned mask, int *a, int *b, int *c);
    void f51cb30(Region2 *o, Region2 *p, int *a, int *b, int *c);
    void f51cd20(int id);
    void f51d6b0(GameScript *vm, unsigned tag, lom_svpay payload, int arg);
    int f51d580(void *);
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
    int f5080d0(int, int, int);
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
    void f4bb140(LOM_VPI a);
    void f4bb160(int a);
    void f4bb180();
    void f4bb460();
    int player_is_local();
    int f4bb5a0();
    int f4bb660();
    void f4bb770();
    int player_set_flag_imp(int, int, int, int);
    void f4bbe50();
    void player_set_controller(int a);
    void f4bbf80(int a, int b, int c);
    void f4bc910();
    int player_set_bar_imps(int a, int b);
    void player_enum_historic_events(GameScript *, int, lom_svpay);
    void player_free_historic_events();
    void f4bcb00();
    void f4bcb20();
    void f4bcb40(LOM_VPI a);
    int player_get_contact_count(int i);
    int player_inc_contact_count(int i);
    int f4bd210(LOM_VPI);
    int player_set_leader_unit_type(int i);
    void f4bdad0(int *p);
    int * player_resource_ptr(int i, int kind);
    int player_resource_get(int, int, int *);
    int player_resource_set(int, int, int);
    int player_count_parties();
    int player_count_units();
    int player_unit_upkeep(int k);
    int player_net_income(int k);
    int f4be140(int);
    void f4bee00();
    int f4bfd00(int a);
    int f4bfd10(int a);
    int f4bfd20(int a);
    int f4bfd30(int);
    int player_highest_keep_level(int *o);
    int player_controls_faith(int k);
    void player_enum_heirs(GameScript *, unsigned int, int *);
    int player_set_heir_as_leader(int u, int idx);
    void f4c1060(int *d);
    void f4c10e0();
    void f506e30();
    int f508150();
    int pal_build_default_light_table();
    int f512240(int);
    int f5122a0(int);
    unsigned char * f523350(int s);
    void f4bbb70(int *, int *);
    void f4bde30();
    int player_sum_initiates();
    int f512300(int, int);
};

struct G11Gr4 {
    unsigned char pad00[104];
    int w[800];
    int f508190(int a);
};

struct G11HA {
    LOMX_D_G11HA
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
    void f50a520(GameScript *, unsigned int, int *);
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
    G11Ob * f51bd20(void *);
    void f51c1e0();
    void f51c220();
    void f51c260();
    void f51c2a0();
    void f51c2e0();
    void f51c320();
    void f51c440();
    void f51c480();
    void f51c4c0(G11Ob *);
    void f51c540();
    void f51c5d0();
    void f51c610();
    void f51c650();
    void f51c6b0();
    int f51d200(D2Sv *, int);
    void f51f440(D2Fp *p);
    void f51f4f0(int c);
    void f51fe70(D2Cmd *c);
    Cq421 * region_map_get();
    void f51cd20(int);
    int f51d580(int *);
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
    int f505a30(int);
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

struct G12Tl {
    G9Ln *h0;
    G9Lm *h1;
    G12Tl * f4ef2c0();
    void f4ef2d0();
    void f4ef2e0();
    int spell_queue_add_request(G9Pk *src, int a, int b);
    int f4ef5b0(G9Pk *src);
    void f530ac0();
    void spell_queue_add_request(char *, ScriptValue);   
};

struct G12Z11 {
    int f00;
    int f04;
    int f08;
    int f0c;
    int f10;
    int f14;
    int f18;
    void sel_clear_combat_group(char c);
    int f5305b0(int);
};

struct G1DS10 {
    unsigned char pad00[28];
    char lom_gap_0[20]; Item *head;
    void f428ba0(GameScript *, unsigned int, int *);
};

struct G1DS6 {
    void f428860(GameScript *, unsigned int, int *);
};

struct G1DS7 {
    unsigned char pad00[28];
    char lom_gap_0[20]; Item *head;
    void f428a30(GameScript *, unsigned int, int *);
};

struct G1DS8 {
    unsigned char pad00[28];
    char lom_gap_0[20]; Item *head;
    void f428ad0(GameScript *, unsigned int, int *);
};

struct G1DS9 {
    unsigned char pad00[28];
    char lom_gap_0[20]; Item *head;
    void f428b40(GameScript *, unsigned int, int *);
};

struct G2eU {
    unsigned char pad00[72];
    char lom_gap_0[72]; EntR *grp;
    void f448f50(int a);
};

struct __attribute__((aligned(8))) G3DDir {
    unsigned char pad00[88];
    char lom_gap_0[4]; float x;
    float y;
    float z;
    void set(float a, float b, float c);   
};

struct G3DLt {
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
    unsigned char pad04[80];
    int f54;
    unsigned char pad58[12];
    int f64;
    unsigned char pad68[16];
    int f78;
    void set(int);  
};

struct G3FLt {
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
    unsigned char pad04[68];
    float f48;
    unsigned char pad4c[88];
    float fa4;
    unsigned char pada8[16];
    float fb8;
    float fbc;
    unsigned char padc0[8];
    float fc8;
    float fcc;
    unsigned char padd0[16];
    float fe0;
    void rot(float a);   
};

struct G3FLtC {
    unsigned char pad004[72];
    float f4c;
    unsigned char pad050[148];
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
    void rot(float a);   
};

struct G3KGrid {
    void f468320(int, int, int, int, int, unsigned int, int);
    int f4a73e0(int, int, int);
    int f4ede30(int, int);
};

struct G3USub {
    int x;
    int y;
    int w;
    int h;
    int id;
    int crop_draw(Surf *src, int px, int py, int a4, int a5);
    int crop_clipped_bounds(int *r, int px, int py);
    int crop_rect(int *r, int px, int py) __asm__("__ZN4G6Sc9crop_rectEPiii");
    unsigned f493a70();
};

struct G4CBq {
    int edit_input_handle_mouse(unsigned int, int, int);
    int edit_input_gesture_code();
    int edit_input_get_data(int a);
};

struct __attribute__((aligned(8))) G4CE {
    int a[52];
    G4CE * f47a730();
    void f47a770();
    void ambient_list_add(int a);
char lom_gap_0[16]; };

struct __attribute__((aligned(8))) G4CSf {
    unsigned char pad00[4972];
    char lom_gap_0[448]; int f136c;
    int f1370;
    unsigned char pad1374[64];
    char lom_gap_1[20]; int f13b4;
    void music_set_volume(int a);
    void sound_set_effects_volume(int v);
    void sound_set_speech_volume(int v);
    void sound_set_ambient_volume(int a);
};

struct G5Arr {
    LOMX_D_G5Arr
    int cap;
    int cnt;
    G5E12 *p;
    int fl;
    int help_panels_allocate(int n);
    int help_panels_add(int);
    void hotkey_table_free();
    int hotkey_table_alloc(int cnt);
    int hotkey_table_add(G6Hk *k);
    void hotkey_table_remove(int a);
    int hotkey_table_get(G6Hk *out, int key);
    int hotkey_table_run_key(int key);
};

struct G5Gs84 {
    int f481820(int);
};

struct __attribute__((aligned(8))) G5GsAA {
    unsigned char base_GameState[143564];
    void f484f40(void *, unsigned int, int *);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G5GsAQ {
    unsigned char base_GameState[143564];
    int f4896e0(int, int);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G5GsAR {
    unsigned char base_GameState[143564];
    int f489710(int);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G5GsY {
    unsigned char base_GameState[143564];
    void f484dc0(int);
char lom_gap_0[25380]; };

struct G5Tab {
    int cap;
    int n;
    int *arr;
    int f486d30(int);
};

struct G5Tab2 {
    int cap;
    int n;
    int *arr;
    int f486d90(int);
};

struct __attribute__((aligned(8))) G6Sh {
    unsigned char pad00[632];
    char lom_gap_0[232]; unsigned char sa[84];
    int formation_add(void *, int);
char lom_gap_1[84]; };

struct G6Tx {
    LOMX_D_G6Tx
    int x;
    int y;
    char *text;
    int len;
    int n10;
    Font_2 *font;
    unsigned char pad18[4];
    unsigned char fl;
    unsigned char pad1d[3];
    int cur;
    int a24;
    int a28;
    int a2c;
    int a30;
    int a34;
    void edit_box_draw(Surf *o, int a, int b);
    int edit_box_text_overflows();
    int edit_box_line_count();
    void edit_box_save_text();
    void edit_box_restore_text();
    void edit_box_set_focused(int on);
    int edit_box_set_start_line(int v);
    int edit_box_start_line();
    int edit_box_scroll_down();
    int edit_box_scroll_up();
    int edit_box_visible_lines();
};

struct __attribute__((aligned(8))) G6Xx {
    unsigned char pad00[72];
    char lom_gap_0[72]; int idx;
    void army_get_group_info(int *a, int *b, char *c, char *d);
};

struct __attribute__((aligned(8))) G7Gs {
    unsigned char base_GameState[143564];
    void script_enum_real_players(GameScript *vm, unsigned tag, lom_svpay p);
    int combat_spells_used_send();
    int combat_spells_used_apply_packet(char *pkt);
char lom_gap_0[25380]; };

struct G7Ks {
    unsigned char pad00[19244];
    SNet *n4b2c;
    unsigned char pad4b30[68];
    int slot[8];
    int f4b4630(int key);
    int f4b6030(int);
    void f4b6050();
};

struct G7Lv3 {
    void net_option_set_value(char, char, int);
};

struct G7Nm {
    void snd_play_file_on_slot(char *s, int f);
};

struct G7Pr {
    unsigned char pad00[564];
    int f4ab250(char *, char *);
};

struct G7Rec {
    LOMX_D_G7Rec
    char b0;
    unsigned char pad01[3];
    int w4;
    int w8;
    int wc;
    int w10;
    int w14;
    int w18;
    void f4a1e00(char c);
    void f4a1e10();
};

struct G8Ar {
    int cap;
    int cnt;
    G8Qe *data;
    void quest_list_dtor_thunk();
    void quest_list_free();
    int f4c3ce0(int n);
    void quest_list_push(int *s);
    int quest_list_find(int v);
    int * quest_list_at(int i);
    int quest_list_set_status(int, char);
    int quest_list_remove(int i);
    int quest_list_read(void *fp);
    int quest_list_write(void *fp);
    void quest_list_enum(int, lom_svpay, GameScript *);
};

struct G8Ax {
    LOMX_D_G8Ax
    int cap;
    int cnt;
    G8Qe *data;
    int f4c3de0(int, char);
    void quest_list_push(int *);
};

struct G8Gc {
    int f4c0300(int p);
};

struct G8Pa {
    int cap;
    char lom_gap_0[4]; int cnt;
    int *data;
    G8Pa * ptr_array_ctor();
    void ptr_array_free_thunk();
    void ptr_array_free();
    int * ptr_array_at(int i);
    int f4c3b20(int a);
    int f4c3b60(int i);
};

struct G8Qb {
    int a;
    char b;
    unsigned char pad05[3];
    G8Qb * quest_state_init();
    G8Qb * quest_state_set(int x, char y);
    void quest_state_set_status(char y);
    char quest_state_get_status();
};

struct G9Cy {
    int map_sprite_set_proc_id(int, int);
};

struct G9Jo {
    unsigned char pad00[196];
    int f4e91a0();
};

struct __attribute__((aligned(8))) G9Sc {
    unsigned char pad00[88];
    char lom_gap_0[8]; int v0[16];
    int v1[16];
    int v2[16];
    int v3[16];
    int v4[16];
    int w198;
    void map_region_clear_strengths();
    void map_region_add_army_strength(char *e);
    void f4c5490(int i);
    void map_region_enum_armies(unsigned int, int *, GameScript *);
    void map_region_enum_cities(unsigned int, int *, GameScript *);
};

struct G9Sq {
    unsigned char pad00[5544];
    int f15a8;
    int f15ac;
    int f15b0;
    unsigned char pad15b4[44];
    void f4ee920(int c, int b, int a);
};

struct GS2 {
    unsigned char base_GameState[143564];
    void f4f0780(const int *);
};

struct GameScript {
    LOMX_D_GameScript
    lom_iptr files[20];
    ScriptValue *stack;
    int sp;
    int stack_limit;
    ScriptDict **dict_stack;
    int dict_top;
    int dict_capacity;
    int unk_68;
    int exit_flag;
    int quit_flag;
    NameRec *name_root;
    int name_next;
    int name_capacity;
    NameRec **names;
    AllocNode *alloc_list;
    int f88;
    int percent_comment;
    int error_code;
    ScriptValue cur_token;
    ScriptValue undef_name;
    int error_aux;
    ScriptValue trace[100];
    int trace_aux[100];
    int trace_index;
    char path_55c[260];
    char path_660[260];
    char path_764[260];
    void *file_868;
    int f86c; lom_iptr f870; lom_iptr f874; int f878; int  f87c;
    char error_source_file[260];
    char error_description[200];
    int error_line;
    int error_column;
    int unk_a54;
    ScriptValue error_operator;
    int unk_a60;
    lom_iptr unk_a64;
    int tab_width;
    int fa6c;
    lom_iptr fa70;
    lom_iptr fa74;
    int cnt;
    int string_bytes;
    int dict_bytes;
    int array_bytes;
    int fa88; int fa8c;
    int name_bytes;
    int fa94; int fa98;
    int alloc_bytes;
    char unk_aa0[4];
    void raise_error(int c);   
    ScriptValue pop();  
    void push(unsigned tag, lom_svpay payload);   
    int reset();   
    int pop_int(int *out);   
    void impl_dir();   
    void impl_file();   
    void impl_closefile();   
    void impl_read();   
    void impl_write();   
    void impl_readline();   
    void impl_aload();   
    void impl_astore();   
    void impl_bitshift();   
    void impl_sqrt();   
    void impl_cos();   
    void impl_sin();   
    void impl_tan();   
    void impl_atan();   
    void impl_and();   
    void impl_not();   
    void impl_or();   
    void impl_xor();   
    void impl_type();   
    void impl_cvi();   
    void impl_cvn();   
    void impl_cvr();   
    void impl_cvf();   
    int len_ctl1(const char *);  
    void impl_cvs();   
    void impl_cvlit();   
    void impl_cvx();   
    void impl_xcheck();   
    void impl_length();   
    void impl_copy();   
    void impl_neg();   
    void impl_abs();   
    void impl_load();   
    void impl_clear();   
    void impl_count();   
    void impl_if();   
    void impl_ifelse();   
    void impl_loop();   
    void impl_repeat();   
    void impl_for();   
    void exec_value(ScriptValue);  
    void exec_checked(unsigned tag, lom_svpay p, int n);   
    void impl_forall();   
    void impl_sort();   
    void impl_rand();   
    void impl_increment();   
    void impl_decrement();   
    void impl_undef();   
    void impl_protectdict();   
    void impl_unprotectdict();   
    void impl_array();   
    void impl_dict();   
    void impl_string();   
    void push_true();   
    void impl_debug();   
    char * f4d1a80(unsigned a, int b, int c);
    void print_helper(int arg);   
    void impl_print();   
    GameScript * f4d2160(int a, int b);
    void f4d2180(int a, int b);
    int release_value(unsigned int, lom_svpay);  
    int free_block(void *block);   
    void script_vm_free_name_tree(G9Nm *n);
    void script_vm_make_string_literal(G9Val *out, char *s);
    void * alloc(int);  
    int tag_eq(int, int);  
    ScriptDictEntry * dict_find(ScriptDict *d, unsigned tag, lom_iptr key);   
    ScriptDictEntry * dict_find_stack(unsigned tag, int key);   
    void replace_array(ScriptArray *a, const ScriptValue *old, const ScriptValue *nw);   
    int bind_array(unsigned tag, ScriptArray *a);   
    void exec_native(unsigned tag, lom_svpay payload);   
    void exec_array_end(unsigned tag, lom_svpay payload);   
    void exec_proc_end(unsigned tag, lom_svpay payload);   
    void exec_dict_end(unsigned tag, lom_svpay payload);   
    void impl_seterrorproc();   
    void impl_geterrorproc();   
    void script_dump_error_call_stack(const char *path);
    void script_show_error();
    void set_error_message(char *msg) __asm__("__ZN4G9Sx26script_raise_error_messageEPc");
    void script_report_current_error() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    int tag_text(int c, int v);   
    void report();   
    void run_string(const char *);  
    int f4d4a10(unsigned *key);
    void script_lex_next_token(G9Sw *out, unsigned *key);
    void f4d57c0(D4Val v);
    void script_vm_new_array(G9Val *out, int n);
    void f4d5c10(const char *);
    void f4d5c70(int);
    char * f4d5ca0(int *, int, int *, int *);
    int f4d5f20(unsigned int, int, int *);
    int f4d5fa0(void *a, int *fp);
    void f4ecc30(int v);
    int f4f2050();
    void a(int, int, int);
    void a();
    void e();
    void throw_error(int code)
    {
        error_code = code;
        report();
        error_code = 0;
        error_aux = 0;
    }
    ScriptValue pop_inline()
    {
        ScriptValue v;
        if (sp < stack_limit) {
            ScriptValue *s = stack;
            int n = sp + 1;
            sp = n;
            v = s[n - 1];
            return v;
        }
        throw_error(6);
        v.tag = 0;
        return v;
    }
    void exec_checked(ScriptValue, int);   
    void exec_value(unsigned int, int);   
    D4Val * pop(ScriptValue *);   
    void push(ScriptValue);   
};
#ifdef __LP64__
static_assert(__builtin_offsetof(GameScript, f88) == 240, "");
static_assert(__builtin_offsetof(GameScript, percent_comment) == 244, "");
static_assert(__builtin_offsetof(GameScript, fa88) == 3664, "");
static_assert(__builtin_offsetof(GameScript, fa8c) == 3668, "");
static_assert(__builtin_offsetof(GameScript, name_bytes) == 3672, "");
static_assert(__builtin_offsetof(GameScript, fa94) == 3676, "");
static_assert(__builtin_offsetof(GameScript, fa98) == 3680, "");
static_assert(__builtin_offsetof(GameScript, alloc_bytes) == 3684, "");
#endif

struct Game_2 {
    unsigned char base_GameState[143564];
    void f488660(short, short);
};

struct Group {
    unsigned char pad00[1508];
    unsigned char bk[160];
    void lst_find_member(G6It *key, int *pb, int *pp, char *p5, char *p4);
    int lst_add_to_group(G6It *item, int idx);
    int lst_remove_member(G6It *key);
    void lst_clear_groups();
    int lst_group_formation_done(int a);
    int lst_enum_group_armies(int, int, lom_svpay, GameScript *);
    int f498830(int a);
    int f498880(int idx);
    int f498aa0(int b, int a);
    int lst_group_army_count(int);
    int lst_group_into_formation(int, int, int, int, unsigned int);
};

struct HelpPanels {
    void uncheck_all();
};

struct Hook {
    int lightning_set_data(void *, int);
    int lightning_get_data(void *, int);
};

struct LfVM : GameScript {
    int f43d6f0(LOM_VPI);
};

struct ListA {
    NodeA_2 *head;
    NodeA_2 *pool;
    int cnt;
    int mode;
    void move_alarm_list_free();
    int move_alarm_list_insert(NodeA_2 *src, int at);
    int move_alarm_list_cancel(int id);
    NodeA_2 * move_alarm_node_alloc();
    void f40d760(void *);
    void f40d770(GameScript *vm, int v);
    int move_alarm_list_load(int *fp);
    int move_alarm_list_save(int *fp);
    void discover_alarm_list_free();
    int discover_alarm_list_insert(G1CNodeB *src, int at);
    int discover_alarm_list_cancel(int id);
    G1CNodeB * discover_alarm_node_alloc();
    void f40e220();
    void f40e250(void *param, int id);
    int discover_alarm_list_load(int *fp);
    int discover_alarm_list_save(int *fp);
};

struct Mis {
    int fx;
    ScriptValue v0;
    ScriptValue v1;
    ScriptValue v2;
    ScriptValue v3;
    int fi;
    int f28;
    int f2c;
    int f30;
    Mis * init();  
};

struct Mount {
    LOMX_D_Mount
    ScriptValue a;
    ScriptValue b;
    ScriptValue c;
    int a18;
    int a1c;
    int a20;
    int a24;
    int a28;
    int a2c;
    Mount * mount_type_ctor();
};

struct Mp2 {
    unsigned char base_Map[2108];
    int f4a6ff0(int, unsigned int, int);
};

struct Mus {
    G7Ifc *s;
    void *fp;
    void snd_stream_close();
    int snd_stream_open_wav(char *name);
    int snd_stream_start_file(char *name, int a);
};

struct Net_3 {
    int f4b4970();
    void f4b6520(int);
    void f4b6f50(int);
    void net_send_file_compressed(int a, int b, int c);
    char * f4b9570(int, int);
    void * m(int, int);
};

struct Net_4 {
    unsigned char pad00[19244];
    SNet *o;
    int f4b30;
    int f4b4560();
    void net_clear_messages();
    int net_open(int a);
    int net_close();
    void net_request_leader(int a);
    int net_count_players_with_leader();
};

struct Obj {
    int f46bfc0();
    int f46c1f0();
    void f46c3f0(int *s, int x, int y);
    void f(int);
};

struct OffPair {
    int a;
    int b;
};

struct OgMp {
    unsigned char pad00[104];
    int n;
    void f(int a, int b);   
    int t(int, int);
    void u(int, int, int, int);
    void f4a0a00(int, int);
    void f4a0a90(int, int);
};

struct QuestLog {
    void clear();
};

struct W4c1Sm {
    int f00;
    unsigned char pad04[740];
    int f2e8;
    int f52c8a0();
    void sel_next_army();
    void sel_previous_army();
    void sel_next_city();
    void sel_previous_city();
    int sel_save_to_file(void *);
    int sel_load_from_file(void *);
    int * sel_find_current_army();
    int sel_add_army(S12Tsp *a);
    void f52e9e0();
    void f52ea30();
    void sel_order_detect_thief();
    void sel_order_surrender();
    void sel_order_rally();
    void f52ed80();
    void f52ee90();
    void f52efa0();
    void f52f240();
    void f52f4e0();
    void sel_use_left_artifact();
    void sel_use_right_artifact();
    void f52fdc0();
    void f52fe20();
    void f52fe80();
    void f52fee0();
    int sel_get_army_and_unit(int **pp, int *pi);
    void f530390();
    int f530420();
    int sel_get_current_city_id();
    int sel_get_current_army_id();
    int f52d1d0();
};

struct Rec : W4c1Sm {
    int f52b6f0(int, unsigned int);
    void selection_clear();
    EntR * f52be20();
    void f52c9f0();
    void f52cb40();
    void c();
};

struct Reg4 {
    void reg(int *);
};

struct ResMgr {
    unsigned char pad00[152344];
    G10Sl2 *c;
    void f4fd740();
    void f4fdc40();
    void * get(int id);   
    void f5000f0(int a);
    struct EngDialog * lookup(int id);   
    int f500dd0(int a, int b, LOM_VPI d, LOM_VPI e);
    void f5047d0(const char *);
    int f505110(int, int);
    int f505a70();
    int f505a90();
    char * f505f10();
    char * f505f30(void *, int, int);
    int f51b9b0();
    void f52cef0(int a, int b);
    void m(char *);
    int f505970(int, int);
    int f5059a0(int, float);
    void f51a860(int, int);
};

struct S12Script : GameScript {
    int pop_short(short *);
    int f43dc30(short *);
};

struct Scr {
    void *h;
    void f4c97c0();
    void f4c97d0();
    int f4c9810();
    int script_window_open(void *inst, void *parent);
    void script_window_destroy();
    void script_window_hide();
    void script_window_clear_list();
    int script_window_save_list(const char *);
};

struct ScriptWin {
    void clear4c9970();
};

struct Sel {
    int state;
    unsigned char pad004[740];
    int f2e8;
    unsigned char pad2ec[276];
    int f52c720(int v);
    int sel_get_current_city_id();
    int sel_get_current_building_id();
    int sel_get_current_army_id();
    int f52d160();
    int sel_get_current_unit_mask();
    int f52d1d0();
    int f52d6f0(int v);
    void f530500();
    void f52b6f0(int, int);
    int * sel_find_current_army();
    void f530390();
};

struct Sliders {
    int * graphic_get_slider(int);
};

struct SlotR {
    LOMX_D_SlotR
    int x00[5];
    int x14;
    int x18;
    int x1c;
    int key;
    unsigned char pad24[40];
    void unit_slot_release();
    int unit_slot_init(int a, int b);
};

struct SlotS {
    int w[19];
    int unit_permanent_polymorph(int def);
    struct G1CLinkT * f529140();
    int f52b110();
    int f52b210();
};

struct SpRec {
    unsigned char pad00[12];
    int kind;
    unsigned char pad10[56];
    int f48;
    int f4efeb0();
};

struct SpellDef {
    void f4f1310(void *, int);
    void f4f1330(void *, int);
};

struct Vec {
    int cap;
    int cnt;
    int *data;
    int sound_queue_add(int);
};

struct VmObj {
    unsigned char pad00[736];
    float ang;
    int idx;
    void f4a6400(float a);
};

struct VmObj_10 {
    void f(int, int);  
};

struct VmObj_11 {
    int n;
    int cap;
    Ui_5d2d10 *arr;
    int f(void *);  
};

struct VmObj_12 {
    void f4bde30();
};

struct VmObj_13 {
    void f4bf000(GameScript *vm, unsigned tag, lom_svpay p);
};

struct VmObj_14 {
    int player_sum_initiates();
};

struct VmObj_15 {
    int * graphic_get_bargraph(int);
};

struct VmObj_16 {
    int lst_group_army_count(int a);
};

struct VmObj_17 {
    char * graphic_get_container(int);
};

struct VmObj_18 {
    int * graphic_get_remap(int);
};

struct VmObj_19 {
    void lst_group_into_formation(int a, int b, int c, int d, int e);
};

struct VmObj_2 {
    bool f410cf0(void *, int);
};

struct VmObj_3 {
    bool f410d10(void *, int);
};

struct VmObj_4 {
    bool f410d30(void *, int);
};

struct VmObj_5 {
    bool f410d50(void *, int);
};

struct VmObj_6 {
    void f(int a, int b);   
    int t(int, int);
    void u(int, int, int, int);
};

struct VmObj_7 {
    void f(int a, int b);   
    int t(int, int);
    void u(int, int, int, int);
};

struct VmObj_8 {
    unsigned char pad00[18476];
    void make(W4c4Ms *m);   
};

struct VmObj_9 {
    void f(int, int);  
};

struct W2Ar {
    int f521ed0();
    int f521fc0();
    int unit_is_leader();
    int unit_is_heir();
    void unit_set_heir_flag(int a);
    int unit_is_polymorphed();
    int unit_get_original_type();
};

struct W2Wrap {
    void f518580(int a);
};

struct W3a3MemStat {
    char *name;
    int *val;
};

struct W4a1B4841b0 {
    void send_computers_assigned_packet();
};

struct W4a2WC {
    int a;
    int b;
    int c;
};

struct W4a3B44c8f0 {
    void virtual_army_save_default();
};

struct W4a3B4c6ad0 {
    void region_map_auto_assign_regions();
};

struct W4b1_40f070 {
    void f40f070(W4b1_Notice *);
};

struct W4b4AI {
    int f51c9e0(int a, int b);
    void f51ca10(int a, int b, int *land, int *water, int *air);
    int f51d580(char *city);
    void f51d6b0(GameScript *, unsigned int, lom_svpay, int);
};

struct W4c2Ac {
    unsigned char pad00[420];
    int ox;
    int oy;
    unsigned char pad1ac[131328];
    short **rows;
    int h;
    int w;
    void f51ab30(int a, int b, int c, int d);
    void f51ab90();
    void f51a860(int, int);
};

struct W4c2Pf {
    int a;
    int b;
    int c;
    int mount_sprites_any();
};

struct W4c4B4a2da0 {
    void lightning_add_bolt(W4c4Lt *p);
};

struct __attribute__((aligned(8))) W4c4Rp {
    char b0[3344];
    char lom_gap_0[68]; int d10;
    int d14;
    int d18;
    int d1c;
    char b1[2184];
    char lom_gap_1[260]; int l15a8;
    void repoBody();
    void f4c05c0();
};

struct W4c5B4ea340 {
    void f4ea340(int a, int b, int c, int d);
};

struct W4c5B4ea470 {
    int * f4ea470(int *o, int a, int b);
};

struct W4c5U420970 {
    int f420970();
    int army_turns_to_destination();
};

struct __attribute__((aligned(8))) W4c6Lo {
    unsigned char base_LocObs[444];
    int map_same_region(int a, int b);
    int f521c70(int a, int b);
char lom_gap_0[36]; };

struct W4c6Lr {
    void f529e40(int r, int idx, int *a, int *b);
};

extern OffPair satellite_child_offsets[];
extern OffPair g_5564d0[];
extern W3a3MemStat g_55e7f0[39];
extern W3a3MemStat g_55e928[39];
extern ScriptValue g_5787c8;
extern ScriptValue g_5787d0;
extern ScriptValue g_5789c0;
extern ScriptValue g_5789c8;
extern ScriptValue g_5789d8;
extern ScriptValue g_578a60;
extern ScriptValue g_578a68;
extern ScriptValue g_578a70;
extern ScriptValue g_578a78;
extern ScriptValue building_delta_proc;
extern ScriptValue g_579068;
extern ScriptValue g_579070;
extern ScriptValue g_579078;
extern ScriptValue g_5792a8;
extern ScriptValue g_579350;
extern ScriptValue g_579360;
extern W4a2WC g_583270;
extern Hook *lightning_current;
extern ScriptValue g_5843e8;
extern ScriptValue net_checksum_proc;
extern ScriptValue net_game_select_callback;
extern ScriptValue g_584400;
extern ScriptValue scenario_name_proc;
extern ScriptValue exit_message_proc;
extern ScriptValue assign_leader_callback;
extern ScriptValue open_wait_net_dialog_proc;
extern ScriptValue g_584438;
extern ScriptValue g_584488;
extern ScriptValue negative_resources_proc;
extern GameScript *g_5845ec;
extern ScriptValue terrain_sprite_brain_proc;
extern ResMgr g_584ae8;
extern ScriptValue g_584c98;
extern ScriptWin g_584d60;
extern Dev *g_58517c;
extern ScriptValue g_5869e8;
extern ScriptValue g_5a799c;
extern ScriptValue g_5a79a4;
extern GameScript *game_script_vm;
extern ScriptValue g_5a7b8c;
extern ScriptValue g_5a7b94;
extern ScriptValue g_5a7b9c;
extern ScriptValue g_5a7ba4;
extern ScriptValue g_5a7bac;
extern ScriptValue script_user_procs[45];
extern ScriptValue select_army_proc;
extern ScriptValue new_location_proc;
extern ScriptValue script_select_city_proc;
extern ScriptValue army_changed_proc;
extern ScriptValue script_select_village_proc;
extern ScriptValue barter_proc;
extern ScriptValue g_5a7c44;
extern ScriptValue g_5a7c5c;
extern ScriptValue g_5a7c64;
extern ScriptValue script_attack_proc;
extern ScriptValue scrolling_percent_nonthief_proc;
extern ScriptValue g_5a7c84;
extern ScriptValue g_5a7c8c;
extern ScriptValue g_5a7c94;
extern ScriptValue g_5a7c9c;
extern ScriptValue combat_percent_thief_detecting_proc;
extern ScriptValue script_knockout_prisoner_proc;
extern ScriptValue script_execute_prisoner_proc;
extern ScriptValue script_interrogate_prisoner_proc;
extern ScriptValue script_torture_prisoner_proc;
extern ScriptValue script_free_prisoner_proc;
extern ScriptValue g_5a7cd4;
extern ScriptValue army_thief_resolve_proc;
extern ScriptValue thief_notification_proc;
extern ScriptValue knockout_prisoner_callback;
extern ScriptValue reset_unit_modifiers_proc;
extern ScriptValue army_free_prisoner_pol_effect_proc;
extern ScriptValue political_attitude_change_proc;
extern ScriptValue g_5a7d14;
extern ScriptValue custom_play_proc;
extern ScriptValue g_5a7d24;
extern ScriptValue g_5a7d2c;
extern ScriptValue g_5a7d34;
extern ScriptValue g_5a7d44;
extern ScriptValue g_5a7d4c;
extern ScriptValue g_5a7d54;
extern ScriptValue g_5a7d5c;
extern ScriptValue finish_combat_proc;
extern ScriptValue g_5a7d6c;
extern ScriptValue start_magic_proc;
extern ScriptValue combat_mouse_track_proc;
extern ScriptValue generic_event_proc;
extern ScriptValue g_5a9e44;
extern ScriptValue g_5a9e4c;
extern ScriptValue g_5aa120;
extern ScriptValue g_5aa158;
extern ScriptValue g_5aa160;
extern ScriptValue g_5aa168;
extern ScriptValue g_5aa170;
extern ScriptValue g_5aa178;
extern ScriptValue g_5aa180;
extern ScriptValue special_building_proc;
extern ScriptValue g_5aa190;
extern ScriptValue g_5aa198;
extern ScriptValue g_5aa1a0;
extern ScriptValue g_5aa1a8;
extern ScriptValue g_5aa1b0;
extern ScriptValue g_5aa1bc;
extern ScriptValue enter_exit_progress_filename_proc;
extern HelpPanels g_5aa1f0;
extern ScriptValue g_5aa1fc;
extern ScriptValue g_5aa204;
extern ScriptValue g_5aa20c;
extern ScriptValue g_5aa214;
extern ScriptValue g_5aa21c;
extern ScriptValue g_5aa224;
extern ScriptValue g_5aa22c;
extern ScriptValue g_5aa234;
extern ScriptValue g_5aa23c;
extern ScriptValue g_5aa244;
extern ScriptValue g_5aa24c;
extern ScriptValue g_5aa6f0;
extern ScriptValue g_5aa6f8;
extern ScriptValue g_5aa700;
extern ScriptValue g_5aa708;
extern ScriptValue g_5ae880;
extern ScriptValue g_5ae888;
extern ScriptValue g_5ae8cc;
extern ScriptValue g_5ae8d4;
extern ScriptValue g_5ae8dc;
extern ScriptValue g_5aec28;
extern ScriptValue g_5aec30;
extern VmObj_3 *g_5aee88;
extern VmObj_5 *g_5aee9c;
extern ListA g_5aeeb0;
extern ListA g_5aeec0;
extern QuestLog quest_log;
extern ScriptValue quest_reset_proc;
extern ScriptValue g_5af0ec;
extern ScriptValue g_5af158;
extern ScriptValue g_5af16c;
extern ScriptValue g_5af178;
extern ScriptValue g_5cca78;
extern ScriptValue g_5cca80;
extern ScriptValue g_5cca88;
extern ScriptValue g_5cca90;
extern ScriptValue g_5cca98;
extern ScriptValue g_5ccaa0;
extern ScriptValue g_5ccaa8;
extern CS3 combat_attacker_unit_outcomes[15];
extern CS3 combat_defender_unit_outcomes[15];
extern ScriptValue g_5cd190;
extern Net_3 g_5cd358;
extern G10Stk *g_5d1f6c;
extern ScriptValue army_stealth_ticks_proc;
extern ScriptValue g_5d2cc8;
extern ScriptValue g_5d2cd0;
extern ScriptValue g_5d2cf0;
extern ScriptValue terrain_sprite_mapfile_proc;
extern ScriptValue map_terrain_sprite_delta_proc;
extern ScriptValue terrain_sprite_setup_proc;
extern ScriptValue terrain_sprite_owner_change_proc;
extern ScriptValue terrain_sprite_barter_value_proc;
extern ScriptValue dungeon_army_instantiate_proc;
extern ScriptValue terrain_sprite_tileset_proc;
extern ScriptValue unit_cost_proc;
extern ScriptValue unit_barter_value_proc;
extern ScriptValue unit_maintenance_proc;
extern ScriptValue unit_level_range_proc;
extern ScriptValue infect_proc;
extern G12Tl enum_files_list;
