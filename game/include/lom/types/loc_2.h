#pragma once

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

    float f4a89d0(int a1, int a2);
    int map_loc_is_explored(int a1, int a2);
char lom_gap_8[388]; };

struct M4a83b0 {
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
    char lom_table_tail[32];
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

    void mask_loc_flags(int a1, int a2);   
char lom_gap_8[388]; };
