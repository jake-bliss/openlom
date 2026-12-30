#pragma once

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
    int net_set_scenario_name(char *a1);
};

struct E2Mk {
    unsigned char pad000[28];
    char lom_gap_0[12]; EntityTable tbl;   
    char lom_table_tail[32];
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
    int f482af0(char *a1);
    int f4839a0(void *a1, void *a2, void *a3);
    int map_write_cells(void *a1);
    int map_write_loc_flags(void *a1);
    int f4bce20(void *a1);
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
    void map_region_set_name(char *a1);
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
