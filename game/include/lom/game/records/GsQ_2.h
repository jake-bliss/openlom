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
    char lom_table_tail[32];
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
    void f4a6700(float *a1, int a2, int a3, Entity *a4);
    void f4a6dd0(void * a1, int a2, int a3);
    void get_loc_flags_xy(unsigned *a1, int a2, int a3);   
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
    int same(unsigned a1, int a2, int a3);
    int eqb(int a1, int a2);
    int eqc(int a1, int a2);
};
