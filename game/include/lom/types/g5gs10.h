#pragma once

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

    int f4815b0(int a1, int a2);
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
    Cq421 * tm();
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
    void f460eb0(int a1);
    unsigned f460fb0();
    int f461020(void * a1);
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

    int f482760(int a1);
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

    int f487220(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16, int a17, int a18, int a19, int a20, int a21, int a22, int a23, int a24, int a25, int a26, int a27, int a28, int a29, int a30, int a31, int a32, int a33, int a34, int a35, int a36, int a37, int a38, int a39, int a40, int a41, int a42, int a43, int a44, int a45, int a46, int a47, int a48, int a49, int a50);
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

    int f489560(char *a1, unsigned a2, lom_svpay a3);
};

struct G5GsAP {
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
    int f482af0(lom_iptr a1);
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

    int f483c90(int a1, int a2);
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
    int f4843d0();
};

struct G5MapB {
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

    int f4f66a0(unsigned a1);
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

    int f4f60f0(int a1);
    void f(int a1);
};
