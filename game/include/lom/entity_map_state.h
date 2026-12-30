#pragma once
#include "fwd.h"
#include "lp64.h"

struct Ar2 {
    unsigned char pad000[64];
    int w;   
    int h;   

    int f45a620(int a1, int *a2, int *a3);
    int f45aa30(int a1, int *a2, int *a3);
    int f45ac60(int a1);
};

struct B407cc0 {
    int f407cc0(int a1, int a2);
};

struct B4c3280 {
    int f4c3280(int a1, int a2, int a3, int a4, int a5);
};

struct Blk {
    int v[16];   
};

struct B5876 {
    int pad[24];   
    Blk blk;   
    unsigned char pad0a4[256];
    int ox;   
    int oy;   
    unsigned char pad1ac[64];
    int f1ec;   
    int f1f0;   
    unsigned char pad1f4[8];
    int f1fc;   
    int f200;   
    unsigned char pad204[20];
    int f218;   
    int f21c;   
    unsigned char pad220[12];
    int f22c;   
    int f230;   
    int f234;   
    int f238;   
    int f23c;   
    int f240;   
    int f244;   
    int f248;   
    int f24c;   
    int f250;   
    int f254;   
    int f258;   
    int f25c;   
    int f260;   
    int f264;   
    int f268;   
    int f26c;   
    unsigned char pad270[131124];
    int f202a4;   
    int f202a8;   
    char **tab;   
    int f202b0;   
    int f202b4;   
    int f202b8;   
    int f202bc;   
    int f202c0;   
    int f202c4;   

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
    void f469ae0(float *);
    void f469b10(float *);
    void f469d80(int a1);
    void f469e80(int a1);
    void load();  
    int set(int);  
    int f504b80();
    int f504ce0(int a1, int a2);
    void f511510();
    void f511ad0();
    void f512300(void *a1, int a2);
    void f512350(int a1, int a2);
    int f5179f0(int, int);
    void f517a50(int, int);
    void f518560(int a1);
    void f518580(int a1);
    void map_view_alloc_vertex_grid();
    int f519b30(int a1);
    int map_view_pick_tile_at_point(int a1, int a2, int *a3);
    void f51ab30(int a1, int a2, int a3, int a4);
    int int_(int a1, int a2, int a3);
    void go(float *a1);
    int g(int a1, int a2);
    int f(int a1, int a2);
    void g();
};

struct EntityTable {
    unsigned char pad000[4];
    char lom_gap_0[4]; int no_sort;   
    Entity **slots;   
    Entity **sorted;   
    int cap;   
    char lom_gap_1[4]; int sorted_count;   
    char lom_gap_2[4]; int max_used;   
    void *aux;   
    int f20;
    char lom_gap_3[4]; int first_dynamic;   
    char lom_gap_4[4]; int f28;
    char lom_gap_5[4]; int f2c;
    char lom_gap_6[4]; int f30;
    char lom_gap_7[4]; int f34;

    int f41fde0(int a1, int a2);
    int f41ffb0(int a1, int a2);
    int f451820(int a1, int a2);
    int f4518d0(int a1, int a2);
    int f452a50(int a1);
    void clear();   
    Entity * get(int);  
    int insert(Entity *a1);   
    int build_sorted_a();   
    int build_sorted_b();   
    int find_by_xy(int a1, int a2);   
    int find_at(int a1, int a2, int a3);   
    void shift_all(int a1, int a2);   
    Entity * find_transient(int a1, int a2);   
    void drop_transients(int a1);   
    void notify_all();   
    int save(void *a1);   
    void clear_flag_bit();   
    void f4f7960();
    void f4fbb10(int a1, int a2);
    G11Ch * f4fbe60(G11Ch *a1, int a2);
    void * f4fbed0(void *a1);
    EntR * f4fbf80(int a1, EntR *a2);
    void f5040d0(void *);
    void f504140(void *);
    void * iter(void *a1, int a2);
    char * find(int a1);
    int go(int a1, int a2);
    Entity * a(int a1);
    Entity * at(int a1);
    int f(int a1, int a2);
};

struct TileDefs {
    unsigned char pad000[24];
    int *tab;   
    char q[16];   
    int n;   

    int lookup(int a1);   
    void * f509280(int a1, LOM_VPI a2);
    void * tileset_self_match(int a1);
    int f509570(void *a1);
};

struct Bolt {
    LOMX_D_Bolt
    unsigned char pad000[4];
    int track_vis;   
    int f8;
    unsigned char pad00c[8];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    int cw;   
    int ch;   
    void *locs;   
    int loc_count;   
    int w;   
    int h;   
    int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    int fa8;
    int fac;
    int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    unsigned char tiledefs[40];   
    char pmap_tail[1852];   

    int f406a80(int a1, int a2);
    void bolt_draw_jagged(int a1, int a2, int a3, int a4);
    void f4a3800(int a1, int a2, int a3, int a4);
    void f4a4be0(int a1);
    int f4a4f20(int a1, int a2, int a3);
    int map_read_cells(int *a1, int a2);
    int map_write_cells(int *a1);
    int map_write_loc_flags(int *a1);
    int map_read_loc_flags(int *a1);
    void f4a6400(float a1);
    float f4a6460();
    int f4a83b0(int a1);
    int f4a8540();
    int f4a8580(int a1);
    int f4a85f0();
    int map_save_level(int a1);
    int map_dist_wrap(int a1, int a2, int *a3, int *a4);
    int f4a8b50(int a1, int a2);
    void map_set_view_rect(int a1, int a2, int a3, int a4);
    int map_build_combat_map();
    void f4a9ad0();
    void map_or_loc_flags_if_masked(unsigned a1, unsigned a2);
    void f4aaf50(int a1, int a2, int a3);
    void map_wrapped_midpoint(int a1, int a2, int a3, int a4, int *a5, int *a6);
    void map_midpoint_loc(int a1, int a2);
    int map_loc_in_player_sight(int a1, int a2);
    int map_loc_is_explored(int a1, int a2);
    void map_set_loc_explored(int, int, int);
    int f4abec0(int, int, unsigned int);
    int map_loc_index_valid(int a1);
    void f4b15e0(unsigned char *a1, S12Tsp *a2);
    void map_path_build_cost_map(char *a1, EntR *a2);
    int f4b17d0(EntR *a1, int a2, int a3, int a4);
    int map_path_make_straight_moves(LOM_VPI a1, int a2, int a3, char *a4, int *a5);
};

struct CSigsPlayer {
    char name[40];   
};

struct Cls4 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void on_place();
    void vslot11();   
};

struct D1CdObj {
    D1CdObj *p0;   
    union {
        char b4;   
        int i4;
    };
    void *info;   
    G10Sk2 *pc;   
    unsigned char pad010[8];
    int sz;   

    void f4f5800();
    void f4f58d0();
    void f4f5900(int a1);
    int f4f5940();
};

struct D1Od {
    unsigned char pad004[48];
    char lom_gap_0[4]; unsigned f34;   
    void *f38;   
    int p3c;   
    char lom_gap_1[4]; int f40;   
    void *f44;   
    unsigned char pad048[12];
    int f54;   
    int f58;   
    char lom_gap_2[4]; int f5c;   
    char lom_gap_3[4]; int f60;   
    char lom_gap_4[4]; int f64;   

    virtual void v0();
    virtual void v1(int *a1);
    virtual void v2(int *a1);
    virtual void v3(int a1, int a2);
    virtual void v4();
    int f4f2de0(int a1, unsigned a2, int *a3);
    unsigned short imp_sprite_current_frame_index();
    int f4f4cf0(char *a1, int a2, unsigned a3, unsigned a4, int a5, int *a6);
    int f4f4d20(void *, unsigned int, int, int, unsigned int, int, void *, int);
};

struct D2Cb9 {
    int f449ab0(char *a1, int a2);
};

struct D2Cmd {
    LOMX_D_D2Cmd
    int kind;   
    int a[12];   

    D2Cmd * f51b760();
};

struct D2LE {
    unsigned char pad000[20];

    void f4bd210(void *a1);
};

struct D2Ld {
    unsigned char pad000[16];
    char lom_gap_0[16]; int f10[22];   
    char lom_gap_1[44]; int f68;   
    int f6c;   
    void *f70;   
    int f74;   
    char f78[64];   

    int f51c790(void *a1);
};

struct __attribute__((aligned(8))) D2Pump {
    unsigned char pad000[104];
    char lom_gap_0[60]; int f68;
    int mode;   

    void f51bab0(int a1);
    int f51bc40();
    int f51bc80();
    int f51bcc0();
    int f51c0e0();
    int f51c0f0();
    int f51c1e0();
    int f51c220();
    int f51c260();
    int f51c2a0();
    int f51c2e0();
    int f51c320();
    void f51c440();
    void f51c480();
    void f51c540();
    int f51c5d0();
    int f51c610();
    int f51c650();
};

struct D4Tn {
    int f4bcbd0(void *a1);
};

struct D5Mv {
    unsigned char pad000[144036];
    int sel;   
    unsigned char pad232a8[27596];

    int f501520(ArmyH_13 *a1, int a2);
};

struct D5Pick {
    int f0;   
    int f4;   
    int f8;   
    void *recs;   
    int f10;   
    int nOpt;   
    int *first;   
    int *start;   
    int *count;   
    int *out;   
    int f28;   
    int nSlot;   
    int outn;   
    int out_34;   
    int *marks;   

    void f5091c0();
    int * f509280(int a1, int *a2);
    int * tileset_self_match(int a1);
    void f509680();
};

struct E1Ln {
    LOMX_D_E1Ln
    unsigned char pad004[56];
    char lom_gap_0[56]; E1Ln *next;   

    virtual void * v0(int a1);
    void clear();
};

struct __attribute__((aligned(8))) E1Pe {
    LOMX_D_E1Pe
    char b[7556];   

    void f4bbf80(int a1, int a2, int a3);
char lom_gap_0[828]; };

struct E1Sb {
    void f51f4f0(int a1);
    void f51fe70(Scen *a1);
};

struct E1T {
    void f4e7ea0();
};

struct E2Cl3 {
    int f4c1ed0(int *a1);
};

struct E2Cl4 {
    int f4c25a0(int *a1);
};

struct Map {
    int track_vis;   
    int f08;   
    int f0c;   
    int f10;   
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_0[4]; int cw;   
    char lom_gap_1[4]; int ch;   
    EngPlayerRec *locs;   
    int loc_count;   
    int f6c;   
    int lh;   
    char lom_gap_2[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_3[4]; unsigned char pad0a8[8];
    char lom_gap_4[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[20];
    char lom_gap_5[4]; int level;   
    char lom_gap_6[4]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void on_place();
    virtual int write(void *a1);
    virtual int read(void *a1);
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual Entity * get_link();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    int f406000(int, unsigned int);
    int f4062c0(int a1);
    int f406380(int a1);
    void f406510(int, int, int, unsigned int, int *, GameScript *);
    int f406a80(int a1, int a2);
    int f406b50(int a1);
    int f4073f0(Entity *, int);
    int f409f70(int a1, int a2, int a3, int *a4, int *a5);
    int f40a0e0(S12Tsp *);
    void f4176d0(int a1);
    void f41d1d0(int a1, int a2);
    void f41fda0();
    int f420910(int a1, int a2);
    int f421960();
    void army_exit_site();
    void f42f120(Map *a1, int *a2, int *a3);
    void f4372e0();
    int rank();   
    void f454200(int a1, int a2, int a3);
    void f455170();
    void set(int a1);   
    void fn_4559a0();   
    int fn_455c60(Entity *a1);   
    void set_456460(int a1);   
    void set_456490(int a1);   
    void f4564b0(int, int, int);
    void f456670(int a1, int a2, int a3, int a4);
    void f456e70(int a1, int a2, int a3);
    void f456fe0(int a1, int a2, int a3);
    void f457150();
    void f457660();
    void f457970();
    void f457b00();
    int f462be0(int a1, int a2);
    void f468320(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    void music_fade_out();
    void sound_stop_ambient_loop();
    void f47af50();
    void path_job_queues_drain();
    unsigned f482ac0(int a1, int a2);
    void f489b70(int *a1);
    void f48cc70(int a1);
    void f4a2e30();
    void free_arrays(int a1);   
    int tile_flags(int a1);   
    unsigned loc_flags(int a1);   
    int loc_step(int a1, int a2, int a3);   
    int cell_index(int a1, int a2);   
    int loc_index(int a1, int a2);   
    int f4a5210(int a1, int a2);
    int get_tile(int a1, int a2);   
    int load_named(int a1);   
    int load_buf(void *a1, int a2);   
    int map_set_terrain(int, int, int);  
    void * f4a5f40(void *a1, int a2, int a3);
    int f4a6180(int a1, int a2);
    int f4a61e0(int a1, int a2);
    void f4a6200(int a1, int a2, float a3);
    void f4a6400(float a1);
    float get_f2e0();   
    void clear_entities();   
    int fn_4a6490(int a1, int a2);   
    float f4a64d0(float a1, float a2);
    void f4a6600(float *a1, int a2, int a3);
    void f4a6700(LOM_VPI a1, int a2, int a3, LOM_VPI a4);
    void sprite_zorder_draw_all(int a1);
    int link_loc(Entity *a1, int a2);   
    int unlink(Entity *a1, int a2);   
    int move_entity(Entity *, int, int);  
    int find_id(int a1, int a2);   
    int f4a6f60(int a1, int a2);
    int f4a73e0(int a1, unsigned a2, int a3);
    int insert_entity(Entity *a1, int a2);   
    int loc_find_id_of_class(int a1, int a2);   
    Entity * loc_find_of_class(int, int);  
    Entity * loc_first_army(int a1);   
    int has_entity(int a1);   
    int f4a83b0(int a1);
    int id_at(int a1, int a2, int a3);   
    int in_view(int a1);   
    void f4a85f0();
    void map_save_level(short a1);
    void f4a8700(short a1);
    int chebyshev(int a1, int a2);   
    float euclid(int a1, int a2);   
    int dist_sq(int a1, int a2);   
    int map_dist_wrap(int a1, int a2, int *a3, int *a4);
    int direction(int a1, int a2);   
    void update_vis(int a1, int a2, Entity *a3);   
    int get_flagword(unsigned int *, int);  
    int dir_bit(int, unsigned int);  
    void notify_loc(int a1);   
    void f4a9d10(int a1);
    void f4a9f50();
    void f4aac90();
    int adjacent(int a1, int a2);   
    int map_midpoint_loc(int a1, int a2);
    int f4aba70(int a1, int a2, unsigned a3, unsigned a4);
    int net_local_computer_id();
    void f4bb160(int a1);
    static Map * __cdecl map_get();
    void f4d05e0(unsigned a1, int *a2);
    void f4ecc90();
    int map_loc_occupied_by_army(int a1);
    int map_loc_free_for_terrain_mask(int, unsigned int);
    int f4edca0(int a1, int a2, int a3);
    int f4ede30(int a1, unsigned a2);
    void f4ee150(int, int, int, int, int, int, int);
    void f4ef070();
    int sprites_save_map_part(void *a1);   
    void f4f76b0();
    void f5047d0(int a1);
    void f504ce0(int a1, int a2);
    void f50ca30(int a1);
    void f519b30(int a1);
    void f51ab30(int a1, int a2, int a3, int a4);
    int unit_is_leader();
    void f52b6f0(int a1, int a2);
    int sel_get_current_army_id();
    unsigned f531fb0(unsigned a1, char *a2);
    int f532820(int, float, int, float, float);
    int f532c30(int **a1, int a2, int a3, int a4);
    int go(Entity *a1, int a2);
    int * a(int a1);
    int b(int a1, int a2);
#ifdef LOMX_INL_LOC
    int loc_x(int l) { return l % f6c; }
    int loc_y(int l) { return l / f6c; }
#else
    int loc_x(int l);
    int loc_y(int l);
#endif
    int c(int a1, int a2);
    int step(int loc, int d) { return neighbours[loc * 8 + d]; }
    void h(int a1, int a2);
    float g(int a1, int a2);
    void s5c5d0();
    int s5c7f0();
    int s5c500();
    int s5c430();
    void k(int a1, int a2, int a3, int a4);
    void f();
    void a(int *, int);
    int a(int, int);
    void a(void *, int);
    void a(void *, int, int);
    void h(int, int, int);
    int insert_entity(void *, int);
char lom_gap_8[388]; };

struct __attribute__((aligned(8))) EngPlayerRec {
    unsigned char pad000[3324];
    char lom_gap_0[68]; int fcfc;   
    unsigned char padd00[4];
    int fd04;   
    int fd08;   
    int fd0c;   
    unsigned char padd10[24];
    char lom_gap_1[4]; unsigned char arr[2176];   
    char lom_gap_2[256]; int f15a8;   
    unsigned char pad15ac[44];
    unsigned f15d8;   
    unsigned char pad15dc[1672];
    char lom_gap_3[412]; unsigned char sub[288];   

    void f4bb160(int a1);
    void f4bfd40(int *a1);
    int f5080d0(int a1, int a2, int a3);
char lom_gap_4[88]; };

struct E2Gs482020 {
    unsigned char pad000[18464];
    char lom_gap_0[11128]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    char lom_gap_1[460]; int selected;   

    void f480060(int a1);
    void f482020();
};

struct E2Lv {
    union {
        int v[19];   
        char raw[76];
    };

    void net_option_set_value(char a1, char a2, int a3);
    void net_option_set_min(int a1, char a2, int a3);
    void net_option_set_max(int a1, char a2, int a3);
    int net_options_turn_time_limit_ms();
    char * net_option_at(char a1);
    void net_set_scenario_name(char *);
};

struct E2Mk {
    unsigned char pad000[28];
    char lom_gap_0[12]; EntityTable tbl;   
    unsigned char pad054[16];
    char lom_gap_1[16]; unsigned *locs;   
    int n;   
    int w;   
    int h;   

    void f468320(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    void map_or_loc_flags_if_masked(unsigned a1, unsigned a2);
    void f4a9f50();
    void f4aac90();
};

struct E2Sw4 {
    unsigned char pad000[8];

    int bitset_write(void *a1);
};

struct E2Sw1 {
    int f0;   
    int f4;   
    int f8;   
    int fc;   
    int f10;   
    int f14;   
    unsigned char a[100];   
    E2Sw4 b;   
    G11Nd_2 *list;   

    void f50a360(void *a1);
};

struct E2Sw3 {
    unsigned char pad000[16];
    int f10[22];   
    int f68;   
    int f6c;   
    D2LE *f70;   
    int f74;   
    char f78[64];   

    int f51c6c0(void *a1);
};

struct E2Sw5 {
    unsigned char pad000[140];
    int st;   
    unsigned char pad090[20];
    int cprog;   
    unsigned char pad0a8[1189];
    char b54d;   
    char b54e;   
    char b54f;   
    unsigned char pad550[1944];
    int a_ce8[5];   
    int a_cfc[5];   
    int a_d10[5];   
    G11Q8w *f_d24;   
    char q[2176];   
    int f_15a8;   
    int f_15ac;   
    int f_15b0;   
    unsigned char pad15b4[1716];

    int tick_alarm_list_save(void *a1);
    int turn_alarm_list_save(void *a1);
    int event_alarm_list_save(void *a1);
    int move_alarm_list_save(void *a1);
    int discover_alarm_list_save(void *a1);
    int champion_brain_list_save(void *a1);
    int f482af0(const char *);
    int f4839a0(void *a1, void *a2, void *a3);
    int map_write_cells(void *a1);
    int map_write_loc_flags(void *a1);
    int f4bce20(int *);
    int quest_list_write(void *a1);
    int region_map_write(void *a1);
    int scenario_flags_write(void *a1);
    int f4f6bc0(void *a1);
    int polymorph_table_save(void *a1);
    int sel_save_to_file(void *a1);
};

struct Region2 {
    int a;   
    int b;   
    unsigned char c8;   
    unsigned char c9;   
    unsigned char pad00a[2];
    char *s;   
    int i10;   
    int i14;   
    int a0[16];   
    int a1[16];   
    int a2[16];   
    int a3[16];   
    int a4[16];   
    int a5[16];   
    int w198;   

    void map_region_init();
    void map_region_free();
    Region2 * map_region_ctor();
    void map_region_dtor_thunk();
    char * map_region_get_name();
    void map_region_set_name(const char *);
    int map_region_has_race(int a1);
    int map_region_has_faith(int a1);
    void map_region_set_race(int a1, int a2);
    void map_region_set_faith(int a1, int a2);
    EntR * f4c54b0(int a1, EntR *a2);
    void f4c5800();
    int map_region_write(void *a1);
    int map_region_read(void *a1);
    void map_region_free_neighbor_list();
    Cq421 * region_map_get();
    char * map_get();
    void f4c6fd0(int a1, unsigned a2, int *a3, GameScript *a4);
    short * f4c70f0(int a1, unsigned a2);
    short * f4c7150(short *a1, unsigned a2);
    int map_region_get_strengths(int a1, int *a2, int *a3, int *a4);
    void map_region_enum_adjacent_regions(unsigned a1, int *a2, GameScript *a3);
    int map_region_add_adjacency(int a1, int a2);
    int f4c8660();
    int f4c8670();
};

struct E2Tm {
    char *a0;   
    int a4;   
    int a8;   
    int ac;   
    Region2 dflt;   
    G9Sc *arr;   
    int cnt;   
    lom_iptr f1b4;   
    int f1b8;   
    char lom_gap_0[4]; char cs[24];   

    void f4c67b0();
};

struct E3Bp {
    unsigned char pad000[92];
    int w;   
    int h;   
    unsigned char pad064[116];

    int f47af50();
    int f4a5240(int a1, int a2);
};

struct E3Cb {
    unsigned char pad000[32];
    char lom_gap_0[32]; Map *map;   

    void f4fc2a0();
};

struct E3Sf {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual int s5(int *a1, int a2, int *a3, int a4, int *a5);
    virtual void s6();
    virtual int s7(int a1, int a2, int a3, int *a4, int a5);
};

struct E4Cn {
    LOMX_D_E4Cn
    void f44b490();
    void f44b4e0();
};

struct E4Tr {
    int x;   
    int y;   
    int w;   
    int h;   
};

struct Ent {
    int a(Entity *, int);
    int a(int);
    int c0();
    int c1();
    void fin(int);
};

struct Ent2 {
    int class_id;   
    int f08;   
    int f0c;   
    int f10;   
    unsigned char pad014[8];
    int location;   
    int f20;   
    int f24;   
    int id;   
    unsigned char pad02c[4];
    unsigned flags;   
    unsigned char pad034[8];
    Entity *next;   
    EntityTable *table;   
    Entity *city_army;   
    int owner;   

    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void on_place();
    virtual int write(void *a1);
    virtual int read(void *a1);
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual Entity * get_link();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    int f50c5d0();
    int go();
};

struct EntC {
    int class_id;   
    int f08;   
    int f0c;   
    int f10;   
    unsigned char pad014[8];
    int location;   
    int f20;   
    int f24;   
    int id;   
    unsigned char pad02c[4];
    unsigned flags;   
    unsigned char pad034[8];
    Entity *next;   
    EntityTable *table;   
    Entity *city_army;   
    int owner;   
    unsigned char pad04c[28];
    int f68;   
    char q[116];   
    int slots[17];   
    unsigned char pad124[544];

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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual int v15();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void on_place();
    virtual int write(void *a1);
    virtual int read(void *a1);
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual Entity * get_link();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    int f43de70(int a1);
    Entity * f43e7b0();
    int f441350(int a1, int a2, int *a3, int a4);
    int f4435c0(int a1, int a2, int a3);
    int f44f190(int a1);
    void f451d30(int, int);
    int slot_fe0(int a1);   
    int city_enum_possible_buildings(GameScript *a1, unsigned a2, lom_svpay a3);
    int go(int a1);
    int f(int a1, int a2, int a3, int a4);
};

struct EntQ {
    int class_id;   
    char lom_gap_0[4]; int f08;   
    char lom_gap_1[4]; int f0c;   
    char lom_gap_2[4]; int f10;   
    char lom_gap_3[4]; unsigned char pad014[8];
    char lom_gap_4[8]; int location;   
    char lom_gap_5[4]; int f20;   
    char lom_gap_6[4]; int f24;   
    char lom_gap_7[4]; int id;   
    char lom_gap_8[4]; unsigned char pad02c[4];
    char lom_gap_9[4]; unsigned flags;   
    char lom_gap_10[4]; unsigned char pad034[8];
    char lom_gap_11[8]; Entity *next;   
    EntityTable *table;   
    Entity *city_army;   
    int owner;   

    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void on_place();
    virtual int write(void *a1);
    virtual int read(void *a1);
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual Entity * get_link();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    int f43de80(int a1);
    int go(int a1);
};

struct EntR {
    LOMX_D_EntR
    int class_id;   
    int f08;   
    int f0c;   
    int f10;   
    unsigned char pad014[4];
    int m18;   
    int location;   
    int f20;   
    int f24;   
    int real_id;   
    int f2c;   
    unsigned flags;   
    unsigned char f34;   
    unsigned char pad035[7];
    Entity *next;   
    EntityTable *table;   
    Entity *city_army;   
    EntR *owner;   
    int f4c;   
    int cur;   
    int eff_move;   
    EntR *f58;   
    int f5c;
    int f60;
    unsigned char pad064[20];
    char b78;   
    unsigned char pad079[71];
    unsigned char fc0;   
    unsigned char fc1;   
    short fc2;   
    char slots[1];   
    unsigned char pad0c5[3];
    int c8;   
    unsigned char pad0cc[28];
    unsigned flags2;   
    unsigned char pad0ec[1100];
    int f538;   
    int v53c;   
    int v540;   
    int f544;
    int f548;   
    int f54c;   
    int f550;   
    unsigned char pad554[88];
    char f5ac;   
    unsigned char pad5ad[3];
    int f5b0;   
    int f5b4;   
    int f5b8;   
    int f5bc;   
    int f5c0;   
    unsigned char pad5c4[4];
    char f5c8;   
    unsigned char pad5c9[19];

    virtual int owner_v();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int v14();
    virtual int player();
    virtual int income(int *a1);
    virtual int v15();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void on_place();
    virtual int write(void *a1);
    virtual int read(void *a1);
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual Entity * get_link();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual int v16(int *a1);
    unsigned int f407bb0(int);
    unsigned int f407be0(int);
    int f407d50();
    unsigned f407d60();
    unsigned f407d70();
    unsigned int f407d80();
    NodeC * army_find_champion_with_brain(int *a1);
    void f410af0(int a1);
    void f411760();
    void f4117f0(int a1);
    int f414d00(int *a1);
    int f414e50(int a1, int *a2);
    void f415170(EntR *, unsigned int);
    int f415430();
    int f4154a0();
    void f4154e0(int a1, int a2);
    int f4155c0();
    int f415610(EntR *a1);
    int f415770(EntR *a1);
    int f415940(EntR *);
    void f415a60();
    void f415b10(int *a1, int a2);
    void f415c20(int *a1, int a2);
    int f415e90(int a1);
    int f415fd0(EntR *);
    int f4164e0(int a1, int a2);
    int f416a30();
    int f4176d0(int a1);
    int pflag();   
    void f419d00(int *a1);
    void f41ae90();
    int f41b670();
    int f41b6d0();
    void f41d220(int a1);
    void f41dc40();
    int f41e170(int a1);
    void f41ed80(int a1);
    void f41efa0(int a1);
    void f420190();
    int f420560();
    int f420580();
    int f420620();
    void f420630();
    int f4207b0(int a1);
    int f420890(int a1);
    int f4208d0(int a1, int a2);
    int f420b80(int a1, unsigned a2, int a3, int a4, int a5, int a6);
    int f421880(int a1);
    int f421960();
    int enter(EntR *, int);  
    void f422d90();
    void army_teleport(int a1);
    int army_unit_military_units_remaining(int a1);
    void army_exit_site();
    void army_split_units_to_player(int a1, int a2);
    int army_turns_to_destination();
    void f426b40(int *a1);
    int f426d20();
    int army_unit_has_special_effect(int a1);
    int path_pool_store(int *a1);
    void path_pool_release_path(int *a1);
    void f42c260();
    void f42c290();
    void *f431160(int a1);
    void f43d490(Entity *);
    void f446580(int a1);
    int f446610();
    void f44ea50(int a1);
    int f451bc0();
    void f451bd0();
    int f458170();
    int f47c9e0(int a1);
    void f483be0(int *a1);
    void f4a6dd0(int *a1, int a2, int a3);
    int f4a7d50(int *a1, int a2);
    void f4ba8d0(int *a1);
    void f4bb140(int *a1);
    void f4bbb70(int *a1, int *a2);
    int army_send_prisoner_and_escort(int a1, int a2);
    void army_make_prisoner_of(char *);
    void army_set_held_prisoner(char *);
    int army_has_prisoners();
    int f4c1c90(unsigned a1);
    int army_prisoners_unconscious();
    int army_is_prisoner();
    int f4c1d30();
    void f4c1d70();
    int f4c2330();
    void army_release_prisoners();
    void f4c23b0(char *);
    void army_restore_from_prisoner();
    void f4c24e0();
    void army_execute_prisoners();
    int f4c2a10(int a1);
    int f4c2a70();
    int army_is_unconscious();
    int army_unit_group_count();
    int f4e7700();
    void f4ecd20(EntR *a1, int a2);
    int f4ee130(int a1);
    int f506100();
    int f506340();
    void f506fb0(int a1);
    int f507150();
    int f5071c0(int a1);
    void f507b00(int a1);
    int f50c7f0();
    unsigned f50c980();
    int f50f7e0(int a1);
    int f51c170();
    int * f521e00();
    __int64 f5221f0(int a1, int a2);
    int f522870();
    void f52bb10(int a1, int a2);
    void selection_clear();
    int f52d160();
    void f52ff40(int *a1);
    int go(S12Tsp *a1);
    int slot();
    Entity * a();
    Entity * b();
    int q();
    void f();
};

struct Entity {
    int class_id;   
    int f08;   
    int f0c;   
    int f10;   
    unsigned char pad014[8];
    int location;   
    int f20;   
    int f24;   
    int id;   
    unsigned char pad02c[4];
    unsigned flags;   
    unsigned char pad034[8];
    Entity *next;   
    EntityTable *table;   
    Entity *city_army;   
    int owner;   
    int f4c;   
    int f50;   
    int f54;   
    int f58;   
    int f5c;   
    int f60;   
    int f64;   
    unsigned char pad068[16];
    unsigned char f78;   
    unsigned char pad079[71];
    int fc0;   
    unsigned char slots[1140];   
    int f538;   
    int f53c;   
    int f540;   
    int f544;   
    int f548;   
    int f54c;   
    int f550;   
    int f554;   
    int f558;   
    unsigned char blk55c[12];   
    unsigned char blk568[36];   
    int f58c;   
    int f590;   
    int f594;   
    int f598;   
    int f59c;   
    int f5a0;   
    int f5a4;   
    int f5a8;   
    char f5ac;   
    unsigned char pad5ad[3];
    int f5b0;   
    int f5b4;   
    int f5b8;   
    int f5bc;   
    int f5c0;   
    int f5c4;   
    char f5c8;   
    unsigned char pad5c9[3];
    int f5cc;   
    char f5d0;   
    unsigned char pad5d1[3];
    int f5d4;   
    char f5d8;   
    unsigned char pad5d9[3];

    ~Entity(); virtual void scalar_dtor_slot(unsigned);
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void on_place();
    virtual int write(void *a1);
    virtual int read(void *a1);
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual Entity * get_link();
    virtual Entity * vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    void f411760();
    Entity * f418f10(Entity *a1);
    Entity * f419d00(Entity *a1);
    void a(void *a1);
    int b(int *a1);
};

struct G10Bf2 {
    unsigned char pad000[4];
    int k4;   
    void *k8;   
    int ic;   
    int i10;   

    int f4f57d0(int a1, int a2, void *a3);
    int f4f5840();
};

struct G10Fq2 {
    unsigned char pad000[316552];
    int slot[8];   
    char dir[260];   

    void f504f60();
    void save_trim_temp_log(int a1, int a2);
    void f5050d0();
    char * f505110(int, int);
};

struct G10Rp {
    unsigned char pad000[143504];
    char lom_gap_0[896]; GameScript *d;   
    unsigned char pad23094[9636];
    char lom_gap_1[852]; union {
        char c;   
        int c4;
    };
    char lom_gap_2[4]; int v;   

    void f4ffed0();
};

struct G11Any {
    unsigned char pad000[294760];
    int w47f68;   
    unsigned char pad47f6c[1440];
    int w4850c;   
    int w48510;   
    unsigned char pad48514[712];

    int f51b9b0();
};

struct G11Gr_3 {
    LOMX_D_G11Gr_3
    int w[512];   
    unsigned char pad800[1320];
    unsigned char arr[2176];   
    unsigned char pad15a8[56];
    unsigned char s[1668];   
    unsigned char x[224];   

    void f508090();
};

struct G11Hd {
    LOMX_D_G11Hd
    int f0;   
    int f4;   
    int f8;   
    int fc;   
    int f10;   
    int f14;   
    unsigned char a[100];   
    char lom_gap_0[4]; unsigned char b[8];   
    char lom_gap_1[8]; G11Nd *list;   

    void f50a1f0();
    int f50a230(void *);
    void f50a4b0();
    int f50a360(void *);
};

struct G11Hd_2 {
    unsigned char pad000[8];
    int f08;   
    int f0c;   
    int f10;   
    unsigned char pad014[112];
    G11En *list;   

    int f50a430(int a1, int a2, int a3, int a4);
    G11En * f50a570(int, int);
};

struct G11J {
    unsigned char pad000[224];

    int f4bace0();
    int f51c0f0();
};

struct __attribute__((aligned(8))) G11Ls {
    unsigned char pad000[676];
    char lom_gap_0[44]; char tbl[1];   

    int f5122a0(const char *);
};

struct __attribute__((aligned(8))) G11Lt {
    unsigned char pad000[676];
    char lom_gap_0[44]; char tbl[1];   

    int f512240(int);
};

struct G11Obj {
    int f4c8660();
};

struct G11Pk2 {
    unsigned char pad000[1704];
    int a;   
    int an;   
    char q[1492];   
    int b;   
    int bn;   
    unsigned char padc8c[15252];
    Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    int selected;   

    void f45cea0(void *a1, void *a2, int a3);
    void f461ec0();
    int f483ba0(int a1);
    void f483be0(void *a1);
    void f484140();
    void f484220();
    int f4849a0(char *a1);
    int f484e10();
    int f485c90(char *a1);
    void f487b10();
    void f4896c0();
    void f48a080(int a1);
    void f4a19c0(int a1, int a2, int a3);
    void net_send_options_packet();
    int f50b9a0();
    int f50b9d0();
    void f4a19c0();   
};

struct G11Q8 {
    LOMX_D_G11Q8
    int w[8];   
    unsigned char pad020[4];

    int f50b780(void *);
    void * operator_new(unsigned a1);
    void operator_delete(void *a1);
};

struct G11Q8w {
    int w[8];   

    int f50b800(void *a1);
};

struct G11Sb_2 {
    int a0;   
    int w;   
    int h;   
    int pitch;   
    int x10;   
    int flags;   
    G6Dds *z18;   
    char *z1c;   

    int f495370(const char *);
};

struct G11Ts {
    unsigned char pad000[16];
    char lom_gap_0[8]; char *recs;   
    int n;   

    char * f508f70(int);
};

struct G12Z3 {
    void f52be00();
    int f52bf50();
};

struct G1AG75 {
    unsigned char pad000[18464];
    char lom_gap_0[11128]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    char lom_gap_1[460]; int selected;   

    int f407550(int, int);
    int go(int a1, int a2);
};

struct G1AM66 {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int cw;   
    char lom_gap_2[4]; int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    char lom_gap_6[8]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    void f406610(int, unsigned int, int *, GameScript *);
    void go(int a1, unsigned a2, int *a3, GameScript *a4);
char lom_gap_8[388]; };

struct G1AM66E {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int cw;   
    char lom_gap_2[4]; int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    char lom_gap_6[8]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    int f4066e0(int a1);
    int go(int a1);
char lom_gap_8[388]; };

struct G1AM68 {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int cw;   
    char lom_gap_2[4]; int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    char lom_gap_6[8]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    int f406810(int a1, int a2, int a3, int a4);
    int go(int a1, int a2, int a3, int a4);
char lom_gap_8[388]; };

struct G1AM6A {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int cw;   
    char lom_gap_2[4]; int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    char lom_gap_6[8]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    int f406a30(int a1);
    int go(int a1);
char lom_gap_8[388]; };

struct G1AM6B {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int cw;   
    char lom_gap_2[4]; int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    char lom_gap_6[8]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    int f406a80(int a1, int a2);
    int go(int a1, int a2);
char lom_gap_8[388]; };

struct G1AM6D {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int cw;   
    char lom_gap_2[4]; int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    char lom_gap_6[8]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    void f406c00(int, unsigned int, int *, GameScript *);
    void go(int a1, unsigned a2, int *a3, GameScript *a4);
char lom_gap_8[388]; };

struct G1AM6E {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int cw;   
    char lom_gap_2[4]; int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    char lom_gap_6[8]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    int f406d30(int a1);
    int go(int a1);
char lom_gap_8[388]; };

struct G1AM6F {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int cw;   
    char lom_gap_2[4]; int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    char lom_gap_6[8]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    int f406e10(int a1);
    int go(int a1);
char lom_gap_8[388]; };

struct G1AM6G {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int cw;   
    char lom_gap_2[4]; int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    char lom_gap_6[8]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    int f406ee0(int a1);
    int go(int a1);
char lom_gap_8[388]; };

struct G1AM6H {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int cw;   
    char lom_gap_2[4]; int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    char lom_gap_6[8]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    int f406fc0(int a1);
    int go(int a1);
char lom_gap_8[388]; };

struct G1AM70 {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int cw;   
    char lom_gap_2[4]; int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    char lom_gap_6[8]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    int f4070a0(int a1);
    int go(int a1);
char lom_gap_8[388]; };

struct G1AM71 {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int cw;   
    char lom_gap_2[4]; int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    char lom_gap_6[8]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    int f407160(int a1, int a2);
    int go(int a1, int a2);
char lom_gap_8[388]; };

struct G1AM72 {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int cw;   
    char lom_gap_2[4]; int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    char lom_gap_6[8]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    int f407270(int a1, int a2);
    int go(int a1, int a2);
char lom_gap_8[388]; };

struct G1AM74 {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int cw;   
    char lom_gap_2[4]; int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    char lom_gap_6[8]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    int f407380(int a1);
    int go(int a1);
char lom_gap_8[388]; };

struct G1APs6E {
    unsigned char pad000[20];
    int ids[144];   
    int ids2[144];   
    int n;   

    int find(int *a1, int a2);   
};

struct G1BGs {
    void event_alarm_broadcast(G1BNodeC *a1);
};

struct G1BNode {
    unsigned char pad000[68];
    char lom_gap_0[12]; G1BNode *f44;   

    void f40b0d0();
    void f40c5a0();
};

struct G1BNode2 {
    unsigned char pad000[56];
    G1BNode2 *f44;   

    void f40c5a0();
};

struct G1BNodeC {
    LOMX_D_G1BNodeC
    int w[26];   
    int idx;   
    G1BNodeC *next;   

    int event_alarm_node_write(int *a1);
    int event_alarm_node_read(int *a1);
    void * operator_new(unsigned a1);
    void operator_delete(void *a1);
};

struct G1BNode_2 {
    unsigned char pad000[72];
    G1BNode_2 *f44;   

    void f40bb30();
};

struct __attribute__((aligned(8))) G1BT {
    unsigned char pad000[48];
    char lom_gap_0[48]; unsigned f30;   

    unsigned int f407ba0();
    unsigned go();
};

struct G1BT3 {
    int f0;   
    int f4;   
    int f8;   
    int fc;   
    int f10;   

    G1BT3 * f40b3d0();
    EntR * go();
};

struct G1BT4 {
    G1BNode *f0;   
    G1BNode *f4;   

    void f40b3f0();
    void go();
};

struct G1BT5 {
    G1BNode_2 *f0;   
    G1BNode_2 *f4;   

    void f40be50();
    void go();
};

struct G1BT6 {
    unsigned char pad000[56];
    int f38;   

    G1BT6 * f40c580();
    EntR * go();
};

struct G1BT7 {
    int f0;   
    int f4;   
    int f8;   
    int fc;   

    G1BT7 * f40c7a0();
    EntR * go();
};

struct G1BT8 {
    G1BNode2 *f0;   
    G1BNode2 *f4;   

    void f40c7b0();
    void go();
};

struct G1BT_5 {
    unsigned char pad000[68];
    int f44;   

    G1BT_5 * f40b0b0();
    EntR * go();
};

struct G1BT_6 {
    unsigned char pad000[72];
    int f48;   

    G1BT_6 * f40bb10();
    EntR * go();
};

struct __attribute__((aligned(8))) G2rIds {
    int a[5];   

    void f455320();
char lom_gap_0[20]; };

struct G2rIds2 {
    int a[5];   
    int u;   
    int d1;   
    int d2;   

    void f4553d0();
};

struct G3AMap {
    unsigned char pad000[84];
    char lom_gap_0[68]; void *tab;   
    unsigned char pad058[4];
    char lom_gap_1[4]; int f5c;
    char lom_gap_2[4]; int f60;
    void *cells;   
    unsigned char pad068[4];
    int w;   
    int h;   

    float avg(int a1, int a2);   
    void f457b60(int, int, int, int, int, int, int, int, int);
    int f4a5170(int a1, int a2);
};

struct G3AMapD {
    unsigned char pad000[100];
    void *locs;   
    unsigned char pad068[4];
    int w;   
    int h;   

    void f455e50(int a1, int a2);
    void f455ef0(int a1, int a2);
    void f455f70(int, int, int);
    void go(int a1, int a2);
};

struct G3CIntRd {
    int pad;   
    int v;   

    int f462fd0(void *);
    int rd(void *a1);
};

struct G3CIntWr {
    int pad;   
    int v;   

    int f462ff0(void *);
    int wr(void *a1);
};

struct __attribute__((aligned(8))) G3CMapRows {
    unsigned char pad000[100];
    char lom_gap_0[84]; int f64;
    char lom_gap_1[4]; unsigned char pad068[4];
    int lw;   
    int lh;   

    int f4562f0(int a1, int a2);
    void rows(int, int, int);  
};

struct G3DBg2 {
    unsigned char pad000[18464];
    Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    int selected;   

    int f45cf70(int *);
    int f45d2e0(int a1, int a2, int a3, int a4, int a5, LOM_VPI a6, LOM_VPI a7, LOM_VPI a8, LOM_VPI a9);
    void f481f40();
    int go(int *a1);
};

struct G3DV64 {
    int pad[24];   
    Blk blk;   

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
    void load();  
};

struct G3FLtB {
    unsigned char pad004[76];
    float f50;
    unsigned char pad054[208];
    float f124;
    float f128;
    unsigned char pad12c[8];
    float f134;
    float f138;
    unsigned char pad13c[16];
    int f14c;
    unsigned char pad150[16];
    int f160;
    unsigned char pad164[142812];
    int f22f40;
    unsigned char pad22f44[68];
    int f22f88;
    unsigned char pad22f8c[260];
    int f23090;
    unsigned char pad23094[528];
    int cur;   
    unsigned char pad232a8[744];
    char dummy;   
    unsigned char pad23591[3];
    unsigned char pad23594[7556];
    int f25318;
    unsigned char pad2531c[21176];
    int f2a5d4;
    unsigned char pad2a5d8[123512];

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
    void rot(float);  
    int f5000f0(int a1);
    int f505110(int a1, int a2);
    int f52cdb0(int a1);
};

struct __attribute__((aligned(8))) G3GGs {
    unsigned char pad000[26176];
    char lom_gap_0[12000]; unsigned f[1889][16];   

    unsigned mask();   
char lom_gap_1[13456]; };

struct G3GMapx {
    unsigned char pad000[100];
    char lom_gap_0[84]; void *locs;   
    int pad;   
    int w;   
    int h;   

    void f4563b0(int, int, int);
    void go(int a1, int a2, int a3);
};

struct G3MSub4d4c {
    void tick_alarm_list_run(GameScript *a1, unsigned a2, int a3);
};

struct G3MapOr {
    unsigned char pad000[100];
    char lom_gap_0[84]; void *locs;   
    char q[4];   
    int lw;   

    void orf(int, int, unsigned int);  
};

struct G3Pair40 {
    unsigned char pad000[64];
    int a;   
    int b;   

    void set(int a1, int a2);   
};

struct G4CLQ {
    LOMX_D_G4CLQ
    void *ev;   
    int b;   
    unsigned char q1[24];   
    unsigned char q2[24];   
    char cs1[24];   
    char cs2[24];   
    int f68;   
    char cs3[24];   
    int on;   
    unsigned char pad088[112];

    int path_job_submit_request(void *a1);
    int path_job_pop_request(void *a1);
    int path_job_push_result(int *a1);
    void f47c040(int *a1);
    void f47c280(void *a1);
    void f47c350();
    void f47c370(void *a1);
    G5MapMv * map_get();
};

struct G4dsMgr {
};

struct G5Gs10 {
    unsigned char pad000[184];
    char lom_gap_0[128]; void *sub;   
    unsigned char pad0bc[1516];
    char lom_gap_1[876]; int f6a8;
    char lom_gap_2[4]; unsigned char pad6ac[1496];
    char lom_gap_3[912]; int fc84;
    char lom_gap_4[4]; unsigned char padc88[15256];
    char lom_gap_5[9200]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    unsigned char pad228a8[4];
    int a228ac;   
    int a228b0;   
    char lom_gap_6[4]; unsigned char pad228b4[2068];
    char lom_gap_7[456]; int selected;   

    void f40aeb0(Buf *a1);
    void f40afc0();
    void f417930();
    void f460eb0(int a1);
    void f461a00();
    int f4819c0(int a1);
    void f481a30(int a1);
    int f481f80();
    void f482020();
    int f482180();
    unsigned f482230();
    int f484e10();
    void f48a0e0();
    void f504810();
    void go();
};

struct G5Gs2 {
    unsigned char pad000[18464];
    char lom_gap_0[11128]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    char lom_gap_1[460]; int selected;   

    void net_on_add_unit(int *a1);
    int f480620(int *a1);
    int f480650(int *a1);
    int f480680(int *a1);
    int send_move_army_packet(int a1, int a2, int a3, int a4, int a5);
    int f480850(void *a1);
    int net_on_stop_army(int *a1);
    int net_on_end_turn(int *a1);
    int turn_end_for_player(int a1);
    int f481290();
    int f481510();
};

struct G5Gs3 {
    unsigned char pad000[18464];
    char lom_gap_0[11128]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    char lom_gap_1[460]; int selected;   

    int f481590(int a1);
};

struct G5Gs4 {
    unsigned char pad000[18464];
    Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    int selected;   
    unsigned char pad230cc[472];
    int f232a4;
    unsigned char pad232a8[27596];
    int f29e74;

    void f4815b0(int, int);
};

struct G5Gs6 {
    unsigned char pad000[18464];
    char lom_gap_0[11128]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    char lom_gap_1[460]; int selected;   

    void f481a10(int a1);
};

struct G5Gs7 {
    unsigned char pad000[18464];
    char lom_gap_0[11128]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    char lom_gap_1[460]; int selected;   

    int f481290();
    void f481f10();
    void map_region_update_ownership();
    Cq421 *tm() { return (Cq421 *)((LOM_UNSHIFTED("include/lom/entity_map_state.h:2593: +: object of unknown layout"), (char *)this + 0x4dd8)); }
};

struct G5Gs81 {
    unsigned char pad000[1624];
    char lom_gap_0[936]; int a658;   
    int a65c;   
    unsigned char pad660[16832];
    char lom_gap_1[10192]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    char lom_gap_2[460]; int selected;   

    void f457f40();
    int f460eb0(int);
    unsigned f460fb0();
    int f461020(int *);
    void f461f60();
    int f481e40(int *a1);
    unsigned mask();
    int go(int *a1);
};

struct G5Gs83 {
    void *head;   
    int *pend;   

    void f481a30(int a1);
    int f4ef340();
};

struct G5GsA {
    unsigned char pad000[18464];
    char lom_gap_0[11128]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    char lom_gap_1[460]; int selected;   

    void f482760(int);
};

struct G5GsAB {
    unsigned char pad000[18464];
    char lom_gap_0[11128]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    char lom_gap_1[460]; int selected;   

    int f485550(char *a1);
};

struct G5GsAC {
    unsigned char pad000[18464];
    char lom_gap_0[11128]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    char lom_gap_1[460]; int selected;   

    int f4855c0(char *a1);
};

struct G5GsAF {
    unsigned char pad000[18464];
    char lom_gap_0[11128]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    char lom_gap_1[460]; int selected;   

    int f487220();
};

struct G5GsAO {
    unsigned char pad000[18464];
    char lom_gap_0[11128]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    char lom_gap_1[460]; int selected;   

    int f489560(char *, unsigned int, int *);
};

struct G5GsAP {
    LOMX_D_G5GsAP
    char g0[176];   
    unsigned char m0[20];   
    unsigned char m1[108];   
    unsigned char m2[1208];   
    unsigned char m3[32];   
    unsigned char m4[40];   
    unsigned char m5[48];   
    unsigned char m6_0[1500];   
    unsigned char m6_1[1500];   
    unsigned char m6_2[1500];   
    unsigned char m6_3[1500];   
    unsigned char m6_4[1500];   
    unsigned char m6_5[1500];   
    unsigned char m6_6[1500];   
    unsigned char m6_7[1500];   
    unsigned char m6_8[1500];   
    char g1[8];   
    unsigned char m7[3224];   
    unsigned char pad47bc[100];
    Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    E1Pe players[16];   
    char p_players_end[20];   
    unsigned char m17[136];   
    unsigned char m18[80];   
    unsigned char m19[200];   
    unsigned char ar[480];   
    char g4[372];   
    unsigned char m20[280];   
    unsigned char m15b[408];   
    unsigned char m21[4];   
    unsigned char pad23064[100];
    int selected;   
    unsigned char pad230cc[204];

    void f4896c0();
};

struct G5GsAU {
    unsigned char pad000[18464];
    char lom_gap_0[11128]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    char lom_gap_1[460]; int selected;   

    int f48a080(int a1);
};

struct G5GsB {
    unsigned char pad000[140];
    int f8c;
    unsigned char pad090[20];
    int fa4;
    unsigned char pad0a8[1189];
    unsigned char f54d;
    unsigned char f54e;
    unsigned char f54f;
    unsigned char pad550[17104];
    Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    int selected;   
    unsigned char pad230cc[204];

    int f482830(int *a1);
    int f482af0(int a1);
};

struct G5GsI {
    unsigned char pad000[1312];
    char lom_gap_0[804]; unsigned char blk[164];   
    int pad[2];   
    char lom_gap_1[8]; unsigned t5cc;   
    char lom_gap_2[4]; int a5d0;   
    char lom_gap_3[4]; unsigned t5d4;   
    char lom_gap_4[4]; int v5d8;   
    char lom_gap_5[4]; unsigned t5dc;   
    char lom_gap_6[4]; int v5e0;   
    char lom_gap_7[4]; unsigned char pad5e4[16956];
    char lom_gap_8[10292]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    char lom_gap_9[460]; int selected;   

    int f483c50(int a1);
    int f4b2390(void *a1);
    int net_receive_chat(int *a1);
    void ui_show_chat_message(int a1, int a2, char *a3);
};

struct G5GsJ {
    unsigned char pad000[18464];
    char lom_gap_0[11128]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    char lom_gap_1[460]; int selected;   

    void f483c90(int, int);
};

struct G5GsS {
    unsigned char pad000[18464];
    char lom_gap_0[11128]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    char lom_gap_1[460]; int selected;   

    int f484220();
    int f4842b0(int *a1);
    int f484360(int *a1);
    void f4843d0();
};

struct G5MapB {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int cw;   
    char lom_gap_2[4]; int ch;   
    EntR **tab;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    char lom_gap_6[8]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    void f481020(EntR *a1);
char lom_gap_8[388]; };

struct G5MapC {
    unsigned char pad000[8];
    void **slots;   
    char q[12];   
    int max_used;   

    int f4f66a0(int);
    int f(int a1);
};

struct G5MapE {
    unsigned char pad000[4];
    int no_sort;   
    Entity **slots;   
    Entity **sorted;   
    int cap;   
    int sorted_count;   
    int max_used;   
    void *aux;   
    unsigned char pad020[4];
    int first_dynamic;   
    unsigned char pad028[16];

    void f4f60f0(int);
    void f(int a1);
};

struct G5MapMv {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int cw;   
    char lom_gap_2[4]; int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    int cnt;   
    int c4;   
    int *c8;   
    int cc;   
    unsigned char pad0d0[4];
    int fd4;
    char lom_gap_6[4]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    int f4a51c0(int a1, int a2);
    int f4b1260(int *, int, int);
    int f4b13a0(int);
    void map_path_init();
    void map_path_free();
    int army_compute_path(void *a1, int *a2);
    int f4b17d0(EntR *a1, int a2, int a3, int a4);
    int map_path_make_straight_moves(void *a1, int a2, int a3, int *a4, int *a5);
char lom_gap_8[388]; };

struct G5NetMsg {
    void f5047d0(int);
};

struct G5PlB {
    unsigned char pad000[5544];
    int f15a8;   
    unsigned char pad15ac[44];
    unsigned char f15d8;   
    unsigned char pad15d9[3];
    int f15dc;
    unsigned char pad15e0[1956];

    int player_is_local();
    void f4bc9c0(Cur *a1);
    void f4bcb20();
};

struct G5PlD {
    int player_set_leader_unit_type(int a1);
};

struct G5Prog7 {
    int f487650(int a1);
};

struct G5ResN {
    unsigned char pad000[144036];
    int cur;   
    int slot[8][256];   
    unsigned char pad252a8[164084];
    SNet *cu;   

    int f52cdb0(int a1);
    int f52cef0(int a1, int a2);
};

struct G5S2 {
    unsigned char pad000[8];
    Entity **items;   
    unsigned char pad00c[4];
    int cnt;   
    unsigned char pad014[16];
    int first;   

    int map_write_scenario_sprites(void *a1);
};

struct G5S3 {
    int scenario_flags_write(void *a1);
};

struct G5S5 {
    unsigned char pad000[4];
    int f4;
    void **arr;   
    unsigned char pad00c[4];
    int n;   

    int f4f7120(void *a1, int a2, int a3);
    void f4fd670();
};

struct G5S8 {
    int f4a5390(void *a1);
};

struct G5Scan {
    unsigned char pad000[8];
    char lom_gap_0[8]; G10E1 **arr;   
    char q[12];   
    char lom_gap_1[12]; int max_used;   
    char lom_gap_2[4]; char r[8];   
    char lom_gap_3[8]; int first;   

    void f481240();
    void f4f7770();
    void f4f77c0();
    void f4f7800();
    void f4f7850();
    void f4f7890();
    void f4f78e0();
    void f4f7930();
    void f();
};

struct G5Sl {
    int f4bb0c0(int a1);
    int f4bb0e0(int a1);
    int player_is_local();
};

struct G5Slot {
    G5Slot * f52b5b0();
    void f52b600();
};

struct G5XferF {
    int net_clear_player_wait_bit(int a1);
};

struct G5XferG {
    int f4b4a50();
};

struct G7E30 {
    void mount_type_release_imps();
    void f4b0dc0(int *a1, int *a2);
};

struct G7Gr {
    void *b;   
    int x;   
    int y;   

    int f4ab1f0(int a1, int a2);
    int f4ab220(int a1, int a2);
};

struct G7Pb {
    unsigned char pad000[12];
    int cap;   
    int cur;   
    short *buf;   

    int lightning_load_palette(const char *);
};

struct G7Rs {
    void net_clear_messages();
    void net_tick_flush_pending();
    void f4b4a50();
    void f4b6f70();
};

struct G7Sub {
    unsigned char pad000[8];
    ItY **items;   
    unsigned char pad00c[4];
    int count;   
    unsigned char pad014[16];
    int first;   

    int f4f6c60(void *);
    void f4f73e0(void *a1, int a2);
    void f4f7c50(void *a1);
    void f4f9c00(void *a1);
    int go(void *a1);
};

struct G7Tab {
    int v[100];   

    void combat_spells_used_clear();
    void combat_spells_used_add(int a1, int a2);
    int combat_spells_used_get(int a1, int a2);
};

struct __attribute__((aligned(8))) G7Tm {
    unsigned char pad000[564];
    char lom_gap_0[164]; char g1[32];   
    char lom_gap_1[32]; char g2[32];   
    char lom_gap_2[32]; float f274;   

    int f4aafe0(int *a1, short *a2, float *a3);
};

struct G8Gm {
    unsigned char pad000[19244];
    Aura *pl;   

    void f4b6f20();
    void f4b6f50(int a1);
    void go();
};

struct GS3 {
    unsigned char pad000[18464];
    Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    int selected;   

    void f416400(int a1);
    Entity * f44c0c0(int a1, LOM_VPI a2);
    void f483be0(void *);
};

struct Game {
    unsigned char pad000[140];
    int f8c;   
    unsigned char pad090[24];
    int fa8;   
    float fac;   
    unsigned char pad0b0[4];
    int cnt;   
    char *rows;   
    float fbc;   
    float fc0;   
    unsigned char pad0c4[1352];
    int f60c;
    int f610;
    unsigned char pad614[20];
    int f628;
    int f62c;
    unsigned char pad630[36];
    int f654;
    int f658;   
    int f65c;   
    unsigned char pad660[40];
    int f688;   
    unsigned char pad68c[28];
    int f6a8;   
    unsigned char pad6ac[1452];
    int fc58;   
    unsigned char padc5c[15128];
    int f4774;   
    unsigned char pad4778[168];
    Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    unsigned char pad228a8[156];
    char *f22944;   
    int f22948;   
    unsigned f2294c;   
    int f22950;   
    unsigned char pad22954[1860];
    int g1[5];   
    int g2[5];   
    int f230c0;   
    int f230c4;   
    int selected;   

    int f453ab0();
    int f453ad0(void *);
    int f454410();
    int f454480();
    int f45c830(LOM_VPI a1);
    void f45c9b0();
    int f45c9e0() __asm__("__ZN4E1Cb13combat_reloadEv");
    void f45cdd0();
    void f4604f0();
    int f4605b0();
    void f461ec0();
    void f480130(int a1, void *a2, int a3, int a4, int a5, int a6, int a7, int *a8, int *a9, int a10, int a11);
    void f481610(int a1);
    int f482af0(char *a1);
    int f483120(char *a1);
    int f483ba0(int a1);
    int f4855c0(char *a1);
    void f488610();
    void f488660(short a1, int a2);
    void f4bc910();
    int go(int a1);
};

struct GameState {
    unsigned char pad000[76];
    char lom_gap_0[36]; unsigned a;   
    int *b;   
    unsigned char pad054[8];
    char lom_gap_1[8]; unsigned a_5c;   
    int *b_60;   
    unsigned char pad064[32];
    char lom_gap_2[32]; unsigned f84;   
    char lom_gap_3[4]; int f88;   
    char lom_gap_4[4]; unsigned char pad08c[1480];
    char lom_gap_5[836]; int f654;   
    unsigned char pad658[48];
    char lom_gap_6[40]; int f688;   
    char lom_gap_7[4]; unsigned char pad68c[28];
    char lom_gap_8[28]; int f6a8;   
    char lom_gap_9[4]; int f6ac;   
    char lom_gap_10[4]; unsigned char pad6b0[1448];
    char lom_gap_11[864]; int fc58;   
    char lom_gap_12[4]; unsigned char padc5c[8];
    char lom_gap_13[8]; int fc64;   
    char lom_gap_14[4]; unsigned char padc68[28];
    char lom_gap_15[28]; int fc84;   
    char lom_gap_16[4]; int fc88;   
    char lom_gap_17[4]; unsigned char padc8c[1496];
    char lom_gap_18[912]; int f1264;   
    char lom_gap_19[4]; unsigned char pad1268[1496];
    char lom_gap_20[912]; int f1840;   
    char lom_gap_21[4]; unsigned char pad1844[12064];
    char lom_gap_22[7260]; int f4764;   
    int f4768;   
    unsigned char pad476c[8];
    int f4774;   
    int f4778;   
    int f477c;   
    unsigned char pad4780[160];
    char lom_gap_23[104]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    int cur;   
    unsigned char pad228ac[2076];
    char lom_gap_24[460]; int selected;   

    void f404d50(int a1, int a2);
    void f404da0(int a1, int a2);
    int f404ee0(char *a1, char *a2);
    void f404f30(unsigned a1, int a2);
    void f404f60(lom_uptr a1, int a2);
    void f404f90(unsigned a1, S12Tsp *a2);
    void f405020(lom_uptr a1, S12Tsp *a2);
    int f4050e0(char *a1, char *a2);
    int f405130(char *a1, char *a2);
    int f4051c0(char *a1);
    int f4051f0(char *a1, char *a2);
    int f4052d0(int a1, int a2, int a3, int a4, unsigned a5);
    void f4076f0(int a1, int a2, int a3);
    void f407860(int a1);
    int f4078c0(int a1);
    int f407c10(int a1);
    void f407c70(int a1);
    void f409c00(lom_uptr a1, lom_iptr a2);
    void f409c50(unsigned a1, int a2);
    void f416400(int a1);
    void f417930();
    int f418f70(EntR *, int);
    void f41d2f0(EntR *a1, int a2);
    void f429150(int a1, int a2, int a3, int a4, int a5);
    int f4298a0(int a1, int *a2, int *a3);
    void barter_send_state(Barter *a1);
    int f43c4e0(int *);
    int f449b10(int *a1);
    S12Tsp * f44c0c0(int a1, int *a2);
    void f454ec0(int a1, int a2);
    int make(int a1, int a2, int a3);   
    int f45b550(int *a1);
    int f45c5e0(int a1, int a2, int a3);
    void f45d090(void *a1);
    void f45d2e0(int a1, int a2, int a3, int a4, int a5, LOM_VPI a6, LOM_VPI a7, LOM_VPI a8, LOM_VPI a9);
    void f4605b0();
    void f460eb0(int a1);
    unsigned f460fb0();
    int path_worker_start_thread();
    int f47c570(int *a1, int a2);
    int f47c9e0(int a1);
    int f4828d0(unsigned char a1, short a2);
    Entity * find(int, int);  
    void fn_483be0(Entity *a1);   
    int f484e10();
    Entity * lookup_army(int, int);  
    Entity * lookup_bldg(int a1, int a2);   
    Entity * lookup_kind3(int, int);  
    int f485670(LOM_VPI a1, int a2);
    void f4869d0(int a1);
    void f487730(int *);
    int f487dc0(int a1, int a2);
    int f487e80(int a1, int a2);
    void f488640();
    void f48a080(int a1);
    void f4a1c10(D5Pl *a1, D5Pl *a2, int a3);
    int player_apply_set_data(int *a1);
    int player_apply_set_name(int *a1);
    void f4c1120(int a1);
    void army_send_free_prisoners(int a1, int a2, int a3, int a4);
    int army_send_stealth_mode(int a1, int a2);
    int army_apply_stealth_mode(int *a1);
    void f4c1e80(int a1, int a2);
    void army_send_execute_prisoners(int a1, int a2);
    void f507260(int a1);
    int f507b60(int *a1);
    void f50ba00();
    int f51ba70();
    int f527920(int *a1);
    void * sel_find_current_army();
    int f52d710(int a1);
    void sel_post_packet_54(int a1);
    int f5303f0(int *a1);
    void sel_post_packet_55(int a1);
    int *p(int o) { return (int *)((char *)this + o); }
    Entity * lookup_city(int a1, int a2);
    MvPl *pl(int o)
    {
        return (o >= 0 && o < 16) ? (MvPl *)((LOM_UNSHIFTED("include/lom/entity_map_state.h:3327: +: object of unknown layout"), (LOM_UNSHIFTED("include/lom/entity_map_state.h:3327: +: rows of 7556 bytes over an object of unknown layout"), (char *)this + o * 0x1d84) + 0x5068)) : 0;
    }
    void go();
    void d(void *a1);
    int * g(int *a1);
};

struct GsPr {
    unsigned char pad000[18464];
    char lom_gap_0[11128]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    char lom_gap_1[460]; int selected;   

    int f4852e0(void *a1);
    int f4852e0(Entity *, int, int *, int *);   
};

struct GsQ {
    unsigned char pad000[1704];
    char lom_gap_0[1008]; int f6a8;
    char lom_gap_1[4]; unsigned char pad6ac[16756];
    char lom_gap_2[10116]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    char lom_gap_3[460]; int selected;   

    int net_handle_hire_unit(void *a1);
    int f45c460(int a1, int a2);
    int f45c5e0(int a1, int a2, int a3);
    int f480130(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int *a8, int *a9, int a10, int a11);
};

struct Holder_2 {
    void *vt;   
    unsigned char pad004[68];
    int f48;   
    int f4c;   

    int f4154a0();
    signed char f4e72b0(int a1);
    void army_layout_unit_groups();
};

struct I3Rec {
    short idx;   
    short b;   
    float b_4;   
};

struct K31Map {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int cw;   
    char lom_gap_2[4]; int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    char lom_gap_6[8]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    float f4a5210(int a1, int a2);
    void f4a6600(float *a1, int a2, int a3);
    void f4a6700(float *, int, int, void *);
    void f4a6dd0(LOM_VPI a1, int a2, int a3);
    int get_loc_flags_xy(unsigned int *, int, int);  
char lom_gap_8[388]; };

struct LfGS {
    unsigned char pad000[18464];
    char lom_gap_0[11128]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    char lom_gap_1[460]; int selected;   

    void f43c480(int a1, int a2, int *a3);
};

struct ListC {
    NodeA *head;   
    NodeA *pool;   
    int cnt;   
    int mode;   
    NodeA *cur;   

    int tick_alarm_list_insert(NodeA *a1, int a2);
    int tick_alarm_list_cancel(int a1);
    NodeA * tick_alarm_node_alloc();
    void tick_alarm_node_recycle(NodeA *a1);
    void tick_alarm_list_clear();
    void tick_alarm_list_run(void *a1, unsigned a2, unsigned a3);
    int tick_alarm_list_load(int *a1);
    int tick_alarm_list_save(int *a1);
    int turn_alarm_list_insert(NodeB *a1, int a2);
    int turn_alarm_list_cancel(int a1);
    NodeB * turn_alarm_node_alloc();
    void turn_alarm_node_recycle(NodeB *a1);
    void turn_alarm_list_clear();
    void turn_alarm_list_run(void *a1, int a2, int a3);
    int turn_alarm_list_load(int *a1);
    int turn_alarm_list_save(int *a1);
    unsigned event_alarm_list_insert(G1BNodeC *a1, unsigned a2, unsigned a3, int a4, int a5);
    int event_alarm_list_cancel(int a1);
    int event_alarm_list_find_by_key(int, int);
    G1BNodeC * event_alarm_node_alloc();
    void event_alarm_node_recycle(G1BNodeC *a1);
    void event_alarm_list_clear();
    int event_alarm_list_load(int *a1);
    int event_alarm_list_save(int *a1);
    void f40e220();
    void champion_brain_list_free();
    int champion_brain_list_set(NodeC *a1);
    int champion_brain_list_remove(int a1);
    int f40f1c0(void *, unsigned int, int, int);
    void champion_brain_list_enum_matching(Entity *, unsigned int, lom_svpay, int, int);
    NodeC * champion_brain_alloc();
    void champion_brain_recycle(NodeC *a1);
    void champion_brain_list_clear();
    void f40f460(GameScript *a1);
    NodeC * champion_brain_list_find(int);
    int champion_brain_list_load(int *a1);
    int champion_brain_list_save(int *a1);
    void f469d80(float a1);
    void f469e80(float a1);
    ListC * display_lock_render_buffer();
    void display_unlock_render_buffer(ListC *a1);
    int f482ac0(int a1, int a2);
    void f495370(char *a1);
    void f495db0(void *a1, int a2, int a3);
    int f4a4b00(int a1);
    void f4a4f20(int a1, int a2, int a3);
    void f4a9ca0(int a1);
    int f4bbf80(int a1, int a2, int a3);
    int f4c10e0();
    int region_map_free();
    void region_map_alloc(int a1, int a2);
    int f4ef2e0();
    void f5000f0(int a1);
    void f504ce0(int a1, int a2);
    void f505970(int a1, int a2);
    void f5059a0(int a1, float a2);
    void f51ab30(int a1, int a2, int a3, int a4);
    int polymorph_table_clear();
    int f52c720(int a1);
};

struct LocObs {
    char *base;   
    int p4;   
    int p8;   
    int cnt;   
    char lom_gap_0[4]; char q[424];   
    char lom_gap_1[24]; int f1b8;   

    void f4a90b0(int a1);
    int map_same_region(int a1, int a2);
    void fn_4c5ef0(int a1, int a2);   
    void region_map_label_connectivity();
    void region_map_clear_cells();
    void f4f76b0();
    int f521c70(int a1, int a2);
    int same(unsigned fl, int b, int a)
    {
        if (fl & 0x100000)
            return 1;
        if ((fl & 0x40000) && (fl & 0x80000))
            return 1;
        if (fl & 0x40000) {
            if (f1b8 == 0)
                region_map_label_connectivity();
            if (b >= 0 && a >= 0 && b < cnt && a < cnt)
                return *(short *)(base + 2 + b * 6) == *(short *)(base + 2 + a * 6) ? 1 : 0;
            return 0;
        }
        if (fl & 0x80000) {
            if (f1b8 == 0)
                region_map_label_connectivity();
            if (b >= 0 && a >= 0 && b < cnt && a < cnt)
                return *(short *)(base + 4 + b * 6) == *(short *)(base + 4 + a * 6) ? 1 : 0;
        }
        return 0;
    }
    int eqb(int a1, int a2);
    int eqc(int a1, int a2);
};

struct Loc_2 {
    char *a0;   
    int a4;   
    int a8;   
    int ac;   
    unsigned char pad010[412];
    void *arr;   
    int cnt;   
    unsigned char pad1b4[8];
    char cs[24];   

    int region_map_alloc(int a1, int a2);
    int f4c7450(int *a1);
};

struct M {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int cw;   
    char lom_gap_2[4]; int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    char lom_gap_6[8]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    float f4a89d0(int a1, int a2);
    int map_loc_is_explored(int a1, int a2);
    int a(int, int);
char lom_gap_8[388]; };

struct M4a83b0 {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int cw;   
    char lom_gap_2[4]; int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    char lom_gap_6[8]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    int f4a83b0(int a1);
    int f(int a1);
char lom_gap_8[388]; };

struct M9Spr {
    void f49dc60(int a1, int a2);
};

struct MapB {
    unsigned char pad000[4];
    int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    int cw;   
    int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    unsigned char pad0a8[8];
    int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    unsigned char tiledefs[40];   
    char pmap_tail[1852];   

    int f4a4b00(int a1);
};

struct MapB6 {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int cw;   
    char lom_gap_2[4]; int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    char lom_gap_6[8]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    void mask_loc_flags(int, unsigned int);  
char lom_gap_8[388]; };

struct MapB9 {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int cw;   
    char lom_gap_2[4]; int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    char lom_gap_6[8]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    int f4131a0(int, unsigned int, int, int);
    int map_loc_occupied_by_army(int a1);
    int near_free(int a1, unsigned a2);
    int go(int a1, unsigned a2, int a3, int a4);
    int f4a7a50(int, unsigned int);
char lom_gap_8[388]; };

struct MapC {
    unsigned char pad000[4];
    int track_vis;   
    int f8;
    unsigned char pad00c[8];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    int cw;   
    int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    unsigned char pad0a8[8];
    int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[8];
    void *fc8;   
    unsigned char pad0cc[8];
    int fd4;   
    unsigned char tiledefs[40];   
    char pmap_tail[1852];   

    int edge_step(int a1, int a2);   
    int f4a4f20(int a1, int a2, int a3);
    int f4a5400(int a1);
    int f4a86a0(int a1);
    int f4b1410(int a1);
    void a(void *a1);
    int f(int a1);
    int m(int a1, int a2);
    void z();
};

struct MapD {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[4];
    float f0c;   
    unsigned char pad010[4];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int f5c;   
    char lom_gap_2[4]; int f60;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    char lom_gap_6[8]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    int f4a5170(int a1, int a2);
    float f4a5210(int a1, int a2);
    int map_fit_terrain_to_elevation(int a1, int a2);
    int f4a59d0(int, int, float);
    int f4a5cb0(int a1, int a2, int a3);
    int f4a5ed0(int a1, int a2, int a3);
    int f4a6200(int, float, float);
    void f4a6470();
    int go(int a1, int a2, float a3);
char lom_gap_8[388]; };

struct MapLoad {
    unsigned char pad000[4];
    int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    int cw;   
    int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    unsigned char pad0a8[8];
    int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    unsigned char tiledefs[40];   
    char pmap_tail[1852];   

    int f4a4be0(int);
};

struct MapQ {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int cw;   
    char lom_gap_2[4]; int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    char lom_gap_6[8]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    int f4a6f60(int, int);
    int loc_has_site(int a1);   
    int f(int a1, int a2);
char lom_gap_8[388]; };

struct MapT {
    unsigned char pad000[4];
    char lom_gap_0[4]; int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    char lom_gap_1[4]; int cw;   
    char lom_gap_2[4]; int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    char lom_gap_3[4]; int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    char lom_gap_4[4]; unsigned char pad0a8[8];
    char lom_gap_5[8]; int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    char lom_gap_6[8]; unsigned char tiledefs[40];   
    char lom_gap_7[32]; char pmap_tail[1852];   

    void f454200(int a1, int a2, int a3);
    float f4a5210(int a1, int a2);
    int map_fit_terrain_to_elevation(int a1, int a2);
    int f4a5cb0(int a1, int a2, int a3);
    void f4a5f40(float *, int, int);
    void go(float *a1, int a2, int a3);
char lom_gap_8[388]; };

struct Map_2 {
    unsigned char pad000[4];
    int track_vis;   
    int f8;
    unsigned char pad00c[8];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    int cw;   
    int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    unsigned char pad0a8[8];
    int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    unsigned char tiledefs[40];   
    char pmap_tail[1852];   

    void f4a90b0(int a1);
    int map_zero_visibility(int a1, int a2, int a3, int a4);
    void f4a9220(int a1, int a2, int a3, int a4);
    void map_zero_visibility();   
};

struct Map_3 {
    unsigned char pad000[4];
    int track_vis;   
    unsigned char pad008[12];
    int wrap;   
    int *neighbours;   
    EntityTable table;   
    void *cells;   
    int cells_count;   
    int cw;   
    int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    unsigned char pad0a8[8];
    int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    unsigned char tiledefs[40];   
    char pmap_tail[1852];   

    int map_read_cells(void *a1, int a2);
    void f4a90b0(int a1);
    int f4a9ca0(int a1);
};

struct Mp2_2 {
    int f4aba70(int a1, int a2, int a3, int a4);
};

struct NodeA {
    LOMX_D_NodeA
    unsigned char pad000[16];
    unsigned f10;   
    int *f14;   
    int f18[1];   
    unsigned char pad01c[36];
    int f40;   
    NodeA *next;   
    int idx;   

    void f40b0e0(GameScript *);
    int f40b180(void *);
    int tick_alarm_node_read(int *a1);
    void * operator_new(unsigned a1);
    void operator_delete(void *a1);
    void go(GameScript *a1);
};

struct NodeB {
    LOMX_D_NodeB
    unsigned char pad000[20];
    unsigned f14;   
    int *f18;   
    int f1c[1];   
    unsigned char pad020[36];
    int f44;   
    NodeB *next;   
    int idx;   

    void f40bb40(GameScript *);
    int turn_alarm_node_write(int *a1);
    int turn_alarm_node_read(int *a1);
    void * operator_new(unsigned a1);
    void operator_delete(void *a1);
    void go(GameScript *a1);
};

struct Notify41 {
    int class_id;   
    int f08;   
    int f0c;   
    int f10;   
    unsigned char pad014[8];
    int location;   
    int f20;   
    int f24;   
    int id;   
    unsigned char pad02c[4];
    unsigned flags;   
    unsigned char pad034[8];
    Entity *next;   
    EntityTable *table;   
    Entity *city_army;   
    int owner;   
    int f4c;
    unsigned char pad050[20];
    int f64;
    int f68;
    int f6c;
    int f70;
    unsigned char pad074[16];
    int f84;

    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void on_place();
    virtual int write(void *a1);
    virtual int read(void *a1);
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual Entity * get_link();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    void f47cc70(void *);
    void f(void *a1);
};

struct Ob47c {
    int class_id;   
    char lom_gap_0[4]; int f08;   
    char lom_gap_1[4]; int f0c;   
    char lom_gap_2[4]; int f10;   
    char lom_gap_3[4]; unsigned char pad014[8];
    char lom_gap_4[8]; int location;   
    char lom_gap_5[4]; int f20;   
    char lom_gap_6[4]; int f24;   
    char lom_gap_7[4]; int id;   
    char lom_gap_8[4]; unsigned char pad02c[4];
    char lom_gap_9[4]; unsigned flags;   
    char lom_gap_10[4]; unsigned char pad034[8];
    char lom_gap_11[8]; Entity *next;   
    EntityTable *table;   
    Entity *city_army;   
    int owner;   
    char lom_gap_12[4]; int f4c;   
    unsigned char pad050[36];
    int f74;   
    int f78;   
    int f7c;   

    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void on_place();
    virtual int write(void *a1);
    virtual int read(void *a1);
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual Entity * get_link();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    float f47ced0(int a1);
    void on_place_47d1a0();   
};

struct OgGS {
    unsigned char pad000[18464];
    char lom_gap_0[11128]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    char lom_gap_1[460]; int selected;   

    void f41c490(int a1, int a2, int a3, int a4);
    void f41ca40(int a1, int a2, int a3, int a4, int a5);
    void f41e1b0(int a1, int a2);
    void f41e200(int a1, int a2);
    int f41e7f0(int a1);
    void f41ea40(int a1);
    void f41eb70(int a1, int a2);
    void f4223b0(int a1, int a2);
    void f440c00(int a1, int a2, int a3, int a4);
    void f44ecf0(int a1, int a2, int a3, int a4);
    void f44f1c0(int a1, int a2, int a3, Entity *a4, int a5);
    void f44f230(int a1, int a2, int a3);
    void f44f2a0(int a1, int a2, int a3, int a4, int a5);
    void f44f4a0(Entity *a1);
    void f4511f0(int a1, int a2, int a3, int a4, int a5);
    void f451dc0(int a1, int a2, int a3);
    void f41c490(int, int, ScriptValue);   
    void f41ca40(int, int, int, ScriptValue);   
    void f440c00(int, int, ScriptValue);   
    void f4511f0(int, int, int, ScriptValue);   
};

struct OhcGS {
    unsigned char pad000[18464];
    char lom_gap_0[11128]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    char lom_gap_1[460]; int selected;   

    void f4f00b0(int a1);
    void f(int a1);
};

struct OhdGS {
    unsigned char pad000[18464];
    char lom_gap_0[11128]; Entity *special_city;   
    unsigned char pad4824[4];
    Entity *special_bldg;   
    Map map;   
    EngPlayerRec players[16];   
    char p_players_end[2080];   
    char lom_gap_1[460]; int selected;   

    void f50d3e0(int a1, int a2, int a3);
    int make(int, int, int);  
};

struct Open {
    char * f4fe5b0(char *a1);
    void f4fe6e0(char *);
};

struct Page {
    unsigned short *pix;   
    int w;   
    int h;   
    int pitch;   
    unsigned short *pal;   
    unsigned flags;   

    int f43b500(const char *);
    int f4a2420(char *a1);
};

struct Pages {
    int graphic_load_page_lbm(char *a1);
    int graphic_get_page(int a1);
};

struct __attribute__((aligned(8))) Prog {
    LOMX_D_Prog
    int a;   
    char lom_gap_0[4]; int b;   
    char lom_gap_1[4]; int cap;   
    int pos;   
    int mode;   

    void f4875f0();
    void f487610(int a1);
    void f487650(int a1);
    void f4876b0();
    void f4876c0(int a1);
    void * operator_new(unsigned a1);
    void set_total(int);
    void step(int);
};

struct Sc512 {
    unsigned char pad000[544];
    unsigned char pad220[88];
    int f278;

    void f512350(int a1, int a2);
    int tri_draw_textured_lit(int a1, LOM_VPI a2, LOM_VPI a3, LOM_VPI a4, int a5);
    int int_(int a1, int a2, int a3);
};

struct Scen {
    unsigned fl;   

    Scen * scenario_flags_ctor();
    void scenario_flags_reset();
    int scenario_flags_read(void *a1);
    int scenario_flags_write(void *a1);
    int scenario_flags_set(int a1, int a2);
    int scenario_flags_get(int a1, unsigned *a2);
    unsigned int f4c9070(unsigned int);
    int f4c9090(int a1);
};

struct SelEnt {
    int cls;   
    int f08;   
    int f0c;   
    int f10;   
    unsigned char pad014[8];
    int f1c;   
    int f20;   
    int f24;   
    int id;   
    unsigned char pad02c[4];
    unsigned flags;   
    unsigned char pad034[8];
    Entity *next;   
    EntityTable *table;   
    Entity *city_army;   
    int owner;   
    unsigned char pad04c[10];
    short f56;   

    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void on_place();
    virtual int write(void *a1);
    virtual int read(void *a1);
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual Entity * get_link();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    void f415170(void *a1, int a2);
    int f420890(int a1);
    int f421880(int a1);
    int f51c170();
    int go(int a1);
    void * g();
    int c();
};

struct Self23 {
    int f43bb30(int a1, int a2, int a3);
    int go(int a1, int a2, int a3);
};

struct Self29 {
    int f43d000(void *);
    int go(void *a1);
    void c(void *a1);
};

struct Self30 {
    int class_id;   
    int f08;   
    int f0c;   
    int f10;   
    unsigned char pad014[8];
    int location;   
    int f20;   
    int f24;   
    int id;   
    unsigned char pad02c[4];
    unsigned flags;   
    unsigned char pad034[8];
    Entity *next;   
    EntityTable *table;   
    Entity *city_army;   
    int owner;   

    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void on_place();
    virtual int write(void *a1);
    virtual int read(void *a1);
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual Entity * get_link();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    int f43d1a0(int a1);
    int go(int a1);
    int c(int a1);
};

struct State {
    unsigned char pad000[143468];
    short b[10];   
    short a[10];   

    void g3b_4604f0();  
    int f4eede0(char *a1);
};

struct W4b4LevelSet {
    int map_save_level(short a1);
};

struct W4c3Cfg {
    int f487360();
};

struct WorldObj {
    unsigned char pad000[44];
    int f2c;   

    void f4f6760(float *a1);
    int f();
};

struct WorldObj_2 {
    int track_vis;   
    int f08;   
    int f0c;   
    int f10;   
    int wrap;   
    int *neighbours;   
    int location;   
    int f20;   
    int f24;   
    int id;   
    unsigned char pad02c[4];
    unsigned flags;   
    unsigned char pad034[8];
    Entity *next;   
    EntityTable *table;   
    Entity *city_army;   
    int owner;   
    unsigned char pad04c[8];
    void *cells;   
    int cells_count;   
    int cw;   
    int ch;   
    void *locs;   
    int loc_count;   
    int lw;   
    int lh;   
    int k74;   
    int k78;   
    int k7c;   
    int k80;   
    int k84;   
    int k88;   
    int k8c;   
    int k90;   
    int k94;   
    int k98;   
    int k9c;   
    int ka0;   
    int ka4;   
    unsigned char pad0a8[8];
    int view_x;   
    int view_y;   
    int view_w;   
    int view_h;   
    unsigned char pad0c0[24];
    unsigned char tiledefs[40];   
    char pmap_tail[1852];   

    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void on_place();
    virtual int write(void *a1);
    virtual int read(void *a1);
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual Entity * get_link();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    int f4a5ed0(int a1, int a2, int a3);
    int f4a9d10(int);
    int go(int a1);
    int c(int a1);
};

struct WorldObj_3 {
    int f4a0ca0(int a1, int a2);
};

extern Blk camera_preset_matrix;
extern Blk g_557820;
extern Blk g_5578a0;
extern G1BT_5 g_578098;
extern G1BT_6 g_5780e8;
extern Entity *attack_target_entity;
extern CSigsPlayer g_583138[];
extern E1Ln *follower_free_list_head;
extern Entity g_583440;
extern E1Ln *g_5836f4;
extern E3Sf *g_584ab0;
extern B5876 g_5876d0;
extern GameState g_5aa12c;
extern Holder_2 combat_defender_army;
extern Entity g_5ab344;
extern Entity g_5ab920;
extern Entity g_5abefc;
extern Entity g_5ac4d8;
extern Entity g_5acab4;
extern Entity g_5ad090;
extern Entity g_5adc50;
extern Entity g_5ae22c;
extern Entity *g_5ae94c;
extern Entity *g_5ae950;
extern Map g_5ae958;
extern EntityTable map_entity_table;
extern I3Rec *map_cells;
extern TileDefs terrain_types;
extern E4Tr *g_5aeb84;
extern ListC g_5aeed0;
extern LocObs region_map;
extern EngPlayerRec player_table[16];
extern G7Tab g_5ccffc;
extern D2Cmd ai_event_type;
