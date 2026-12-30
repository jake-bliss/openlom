#pragma once
#include "lp64.h"
#include "fwd.h"
#include "types/surf_rec.h"

struct B10bSo {
    void *field000;
    int mg;
    void *src;
    int field00c;
    int field010;
    int tot;
    int flags;
    int field01c;
    int tag;
    int pay;
    int cur;
    unsigned char pad02c[16];
    int f3c;
    int f40;
    unsigned char f44;
    unsigned char pad045[3];
    int f48;
    int f4c;
    int f50;
    void f430730(Surf *, int, int);
    void f46bad0(Surf *, int, int);
    void f430500(int, int, int);
    void button_draw(Surf *, int, int);
    void edit_box_draw(Surf *, int, int);
    void ui_selection_box_draw(Surf *, int, int);
    void f4eba40(Surf *, int, int);
};

struct B479a00 {
    void music_set_volume(int);
};

struct B47a830 {
    void sound_play_ambient_loop(int);
};

struct B47fe80 {
    void f47fe80(int, int, int);
};

struct B47fed0 {
    void f47fed0(int, int, int, int);
};

struct B47ff70 {
    void f47ff70(int, int, int);
};

struct B47ffc0 {
    void f47ffc0(int, int, int);
};

struct B480010 {
    void f480010(int, int, int);
};

struct B4888 {
    unsigned char base000[1704];
    union {
        int field6a8;
        char b6a8;
    };
    unsigned char pad6ac[1496];
    union {
        int fieldc84;
        char bc84;
    };
    unsigned char padc88[15124];
    int f479c;
    int f47a0;
    int f47a4;
    int f47a8;
    int f47ac;
    unsigned char pad47b0[2108];
    int field4fec;
    int field4ff0;
    unsigned char pad4ff4[123096];
    int f45c7b0();
    unsigned f481b40();
    void f484aa0(int, int);
    int f488540();
    int f4885e0();
    void f4b8e20(int);
    void f461a00();
    int turn_end_for_player(int);
    void f482a20(int, int, int);
    EntR * f482ac0(int, int);
};

struct B4b3cb0 {
    void snd_set_mood_level(int);
};

struct B4bbcc0 {
    void f4bbcc0(int, int);
};

struct B4bebc0 {
    void player_send_set_data(int, int, int, int);
};

struct B4ecdf0 {
    void f4ecdf0(int, int, int, int, int *);
};

struct B508a00_d2 {
    void f508a00(int, int, int, int);
};

struct Blit {
    int field000;
    int cap;
    int area;
    int over;
    int *rects;
    int f14;
    int f18;
    int f1c;
    int f20;
    int dirty_region_add_rect(int, int, int, int);
    int f476e10(Blit *);
    void f476fb0(int, int, int, int);
    int f477010(int, int, int, int);
    int dirty_region_add_rect(G7Rect);   
    int f476fb0(G7Rect);   
};

struct Bmp {
    char *bits;
    int field004;
    char lom_gap_0[4]; int field008;
    char lom_gap_1[4]; int stride;
    char lom_gap_2[4]; int field010;
    char lom_gap_3[4]; unsigned flags;
    void surface_allocate(int, int, int);
#ifdef __LP64__
                    
#endif
};

struct Box {
    void * widget_get_rect(void *);
    void f471490();
};

#pragma pack(push, 1)
struct Buf {
    unsigned char pad000[4];
    char type;
    unsigned char pad005[1];
    unsigned char f6;
    unsigned char pad007[1];
    unsigned char f8;
    unsigned char pad009[255];
    int f48cc70(char) __asm__("__ZN6G5PktD21packet_init_with_typeEc");
    void f48cc40();
};
#pragma pack(pop)

struct D1Bf {
    unsigned mask;
    unsigned field004;
    unsigned field008;
};

struct D1Dd {
    virtual long __stdcall v0();
    virtual long __stdcall v1();
    virtual long __stdcall v2();
    virtual long __stdcall v3();
    virtual long __stdcall v4();
    virtual long __stdcall v5();
    virtual long __stdcall v6(void *, void **, void *);
};

struct Gfx {
    unsigned char pad000[444];
    int f1bc;
    int f46a050(int);
    void display_present_back_buffer();
    Surf * display_lock_back_buffer();
    void display_unlock_back_buffer(int *);
    void f500650(int, int, int, int);
    int f503790(int, int, int);
    int f504740(unsigned short);
    int f504b20();
    int f504ce0(int, int);
    int f51a850();
    int display_create_offscreen_surface(int, int, int, int);
    int display_init_directdraw();
    void display_restore_primary();
    void display_shutdown();
    Surf * display_lock_render_buffer();
    void display_unlock_render_buffer(int *);
    void f476c20();
    void f4779b0(int, int, int, int, int);
    int edit_mode_set(int);
    void f4fe370();
    int f5000f0(int);
    int f5007e0(int);
    void f5043f0(unsigned int, int, int);
    int f5047e0(char *, const char *, int);
    char * f505110(int, int);
    int f51b9b0();
    void f500650(G7Rect);   
};

struct D1Gfx : Gfx {
    void f476c20();
    void display_blit_dirty_rects(Blit *);
};

struct __attribute__((aligned(8))) D1Snd {
    unsigned char base000[5048];
    int sound_find_free_channel();
    int f478a70(int);
    void sound_release_slot(int *, void **);
    int f478c00(int);
char lom_gap_0[472]; };

struct Imp {
    int field000;
    int field004;
    S12Tsp **arr;
    int field00c;
    int field010;
    unsigned char pad014[4];
    int hi;
    unsigned char pad01c[8];
    int lo;
    unsigned char pad028[8];
    int field030;
    int field034;
    int field038;
    int f3c;
    int field040;
    int field044;
    int field048;
    int field04c;
    unsigned char pad050[12];
    int field05c;
    int field060;
    unsigned char pad064[12];
    int field070;
    unsigned char pad074[28];
    int field090;
    int f94;
    unsigned char pad098[24];
    unsigned field0b0;
    unsigned field0b4;
    unsigned field0b8;
    int field0bc;
    int field0c0;
    int field0c4;
    int field0c8;
    unsigned char pad0cc[28];
    int field0e8;
    int field0ec;
    int field0f0;
    unsigned char pad0f4[32];
    int field114;
    int f118;
    unsigned char pad11c[48];
    int field14c;
    int f150;
    unsigned char pad154[16];
    int field164;
    int field168;
    int field16c;
    S12Sub2 *field170;
    int f174;
    unsigned field178;
    unsigned char pad17c[4];
    int field180;
    int field184;
    int field188;
    int field18c;
    int field190;
    int field194;
    int field198;
    unsigned char pad19c[40];
    int f4552b0(int);
    void f455540(int *, int);
    int cursor_drag_box_active();
    void f471950();
    void cursor_set_position(int, int);
    void f472700(int, int, int) __asm__("__ZN5G4CUi7f472700Eiii");
    int cursor_set_type(unsigned int);
    int f4727b0(unsigned char *);
    void drag_box_start();
    void drag_box_stop();
    int * drag_box_rect_pointer();
    int f472df0(int, int);
    void f473870(int);
    int f407d50();
    int f420580();
    int f420620();
    int f454ec0(int, int);
    int f458170();
    int f46c700(int, int, int);
    void cursor_set_visible(int);
    void cursor_overlay_erase();
    void cursor_redraw();
    void f472b80(int, int);
    void tooltip_hide();
    void tooltip_reset();
    void tooltip_tick();
    void tooltip_set_borders(int *);
    void cursor_warp(int, int, int);
    W4a2WC * cursor_save_state(void *);
    void cursor_restore_state(void *);
    void cursor_show_system();
    void cursor_show_wait();
    int f47b490(int, int, int);
    unsigned int f482ac0(int, int);
    int f484e10();
    int f48dd30(int, int, int);
    int f4a6180(int, int);
    int f4a6e60(int, int);
    int f4a8470(int, int, int);
    int f4d05e0(int, int);
    int f4d09a0(int, int, int);
    int f4fbe20();
    int f4fc070(D2Bq *, int);
    int f4fe020();
    int f4fe180();
    int f500bb0();
    int f500bf0(int, int);
    unsigned int f500e00(int, int);
    int f5017d0(int, int, int);
    int f503040(int);
    int f503250(int, int, int);
    int f5041a0(int, int);
    int selection_clear();
    int f52be00();
    int f52c0c0(int, int, int, int, int);
    int sel_get_current_city_id();
    int sel_get_current_army_id();
    Imp * sel_find_current_army();
    void f52e220(S12Tsp *);
};

struct D1UiP {
    void f473790(unsigned int, unsigned int, char *, int, int);
};

struct D2Ra4 {
    unsigned char pad000[1664];
    int f680;
    G6Dds *field684[1];
    unsigned char pad688[72];
    unsigned short *cache;
    int cap;
    int used;
    int display_create_offscreen_surface(int, int, int, int);
    int gfx_fit_surface(int, int, int, int);
    unsigned short * gfx_find_or_add_palette(unsigned char *, void *);
    char * f4fe670(char *);
};

struct D2Sc {
    virtual int __stdcall v0();
    virtual int __stdcall v1();
    virtual int __stdcall v2();
    virtual int __stdcall v3();
    virtual int __stdcall v4();
    virtual int __stdcall v5();
    virtual int __stdcall v6();
    virtual int __stdcall v7();
    virtual int __stdcall v8();
    virtual int __stdcall v9();
    virtual int __stdcall v10();
    virtual int __stdcall v11();
    virtual int __stdcall v12();
    virtual int __stdcall v13();
    virtual int __stdcall v14();
    virtual int __stdcall v15();
    virtual int __stdcall v16();
    virtual int __stdcall v17();
    virtual int __stdcall v18();
    virtual int __stdcall v19();
    virtual int __stdcall v20();
    virtual int __stdcall v21();
    virtual int __stdcall v22();
    virtual int __stdcall v23();
    virtual int __stdcall v24();
    virtual int __stdcall v25(int, int *, int, int);
    virtual int __stdcall v26();
    virtual int __stdcall v27();
    virtual int __stdcall v28();
    virtual int __stdcall v29();
    virtual int __stdcall v30();
    virtual int __stdcall v31();
    virtual int __stdcall v32(int);
};

struct __attribute__((aligned(8))) D2Scr {
    unsigned char pad000[4];
    char lom_gap_0[4]; int dir;
    unsigned char pad008[412];
    int px;
    int py;
    unsigned char pad1ac[12];
    int f1b8;
    int f1bc;
    int f1c0;
    int f1c4;
    int f1c8;
    int f1cc;
    int f1d0;
    int f1d4;
    int f1d8;
    int sx;
    int sy;
    int f1e4;
    int f1e8;
    int f1ec;
    int f1f0;
    unsigned char pad1f4[8];
    int f1fc;
    int f200;
    int f204;
    int f208;
    int f20c;
    unsigned char pad210[4];
    int lock;
    void f5195c0(char);
    void f51a930();
};

struct D2Sm2 {
    int rect[9];
    int surf;
    int field028[17];
};

struct D2Sq {
    D2Sm *field000;
    int field004;
    void *buf;
    short pal[256];
    int field20c;
    int field210;
    int field214;
    int field218;
    int field21c;
    int field220;
    int field224;
    void f530f00();
    int f531120(char *, int);
    void f531930();
    void f5319b0(int, int, int);
    void f531030();
};

struct __attribute__((aligned(8))) G2aSlot431160 {
    char field000[76];
    int f529140();
char lom_gap_0[44]; };

struct __attribute__((aligned(8))) D2Un2 {
    unsigned char pad000[72];
    char lom_gap_0[72]; int field048;
    char lom_gap_1[4]; int field04c;
    char lom_gap_2[4]; int field050;
    char lom_gap_3[4]; unsigned char pad054[112];
    char lom_gap_4[104]; unsigned char sl[1140];
    void *f431160(int);
char lom_gap_5[660]; };

struct D3Ui47b920 {
    unsigned char pad000[440];
    int f1b8;
    unsigned char pad1bc[176];
    void *hwnd;
    unsigned char pad270[10620];
    int f2bec;
    unsigned char pad2bf0[496];
    int f2de0;
    unsigned char pad2de4[24];
    int f2dfc;
    unsigned char pad2e00[131324];
    unsigned char f22efc;
    unsigned char pad22efd[935];
    int idx;
    unsigned char pad232a8[4];
    char rec[1];
    unsigned char pad232ad[3];
    unsigned char pad232b0[8532];
    int f25404;
    unsigned char pad25408[21136];
    int f2a698;
    int f500bf0(int, int);
    int f47b920(int, int, int);
};

struct D4Ds {
    short *buf;
    int field004;
    char lom_gap_0[4]; int field008;
    char lom_gap_1[4]; int field00c;
    void f495640(void *, int, int, short, int, int, int);
    void f43abd0(void *, int *, int, int, int, int);
};

struct D4Rm {
    int f489b50(int);
};

struct D4Surf : SurfRec {
    void f494a50(int, int, int, int, unsigned int);
    void f494e60(int, int, int, int, unsigned int);
};

struct D4Zs {
    char *next_in;
    int avail_in;
    int field008;
    char *next_out;
    int avail_out;
    unsigned char pad014[12];
    int field020;
    int field024;
};

struct D5Msg {
    int hwnd;
    int message;
    int wp;
    int lp;
    int time;
    int px;
    int py;
};

struct D5SmkH {
    int field000;
    int field004;
    void *buf;
    unsigned char pad00c[536];
    int field224;
    unsigned field228;
    int *field22c;
    int field230;
    void f531030();
    void f530ef0();
    void f530f00();
};

struct G7Pq {
    void f4b3a40();
    void snd_build_mood_track_name();
    void snd_start_mood_music();
    int snd_play_file_on_slot(char *, int);
    int f4b3680(char *);
    void snd_set_mood_level(int);
};

struct D5Sub : G7Pq {
    unsigned char pad000[4];
    int f4;
    unsigned char pad008[4008];
    int fieldfb0;
    unsigned char padfb4[1024];
    int field13b4;
    void f4b2fb0();
    void snd_play_faith_music(int);
    void tooltip_tick();
    void f482230();
    void f4b2820();
    void f4b4200();
};

struct Dlgs {
    unsigned char pad000[152344];
    G10Fn *head;
    unsigned char pad2531c[636];
    int field25598;
    unsigned char pad2559c[4];
    void *tab;
    unsigned char pad255a4[144];
    int field25634;
    int f500050(unsigned int, int);
    G10Sl2 * f5005f0(unsigned int);
    void f500710(unsigned int, int);
    void f500780(unsigned int);
    int f505700(unsigned int);
    int f505750(unsigned int);
    int f4ffcf0(unsigned int);
    int f4fffc0(unsigned int);
    int f500570(unsigned int);
    int f5056a0(unsigned int);
};

struct E1Al {
    int * dialog_item_at(int);
    void * dialog_item_bounds(void *);
};

struct E1RlM {
    int field000;
    int field004;
    int field008;
    int field00c;
    void *field010;
    unsigned char pad014[16];
    void dirty_region_draw_outlines(D4Surf *, unsigned int);
};

struct Pg2 {
    unsigned char *buf;
    int field004;
    int field008;
    unsigned field00c;
    unsigned short *pal;
    unsigned char fl;
    unsigned char pad015[11];
    int f47efd0(int, int, int);
    void f4946d0(int, int, int, int, int);
    void f497270(int, int, unsigned int, int, unsigned short);
    void surface_allocate(int, int, int);
};

struct E1Menu {
    unsigned char pad000[60];
    Font *font;
    unsigned char pad040[16];
    Pg2 pl;
    unsigned char pad070[56];
    unsigned char pt[8];
    unsigned char pad0b0[28];
    int field0cc;
    int field0d0;
    int field0d4;
    int field0d8;
    int field0dc;
    int field0e0;
    int field0e4;
    unsigned char pad0e8[1432];
    void *field680;
    G6Dds *field684;
    void *field688;
    unsigned char pad68c[141436];
    E1RlM rl[4];
    unsigned char pad22f98[92];
    int field22ff4;
    unsigned char pad22ff8[173492];
    int field4d5ac;
    unsigned char pad4d5b0[28];
    int field4d5cc;
    int field4d5d0;
    void f4779b0(int, int, int, int, unsigned int);
    void display_restore_primary();
    void display_blit_dirty_rects(E1RL *);
    int f502bd0();
};

struct Surf {
    LOMX_D_Surf
    unsigned short *bits;
    int field004;
    char lom_gap_0[4]; int mode;
    char lom_gap_1[4]; int pitch;
    char lom_gap_2[4]; int field010;
    char lom_gap_3[4]; int flags;
    G6Dds *field018;
    char *z1c;
    void m438950(void *, int, int);   
    void m43aaa0(void *, int, int, unsigned char);   
    void f47fd20();
    void surface_clear_fields() __asm__("__ZN4G6Pl20surface_clear_fieldsEv");
    int surface_set_sub_rect(Surf *, int *);
    Surf * f4950c0(int);
    Surf * f4950f0(int, int);
    void surface_free() __asm__("__ZN4G6Pl12surface_freeEv");
    void f495db0(void *, int, int) __asm__("__ZN5E2Pl37pl_blitEP4E2Spii");
    void f495f90(void *, int, int, int, int);
    void f4960f0(void *, int, int, int, int);
    void f496250(void *, int, int, int, int);
    void a();
    void b(int, int);
    int f43b500(int);
    void f46ba80();
    void sound_manager_shutdown();
    int f47efd0(int, int, int);
    void graphic_table_free();
    void f4944b0();
    void f494560();
    void crop_payload_release();
    void f4946d0(int, int, int, int, int);
    void surface_unlock();
    int surface_lock(G6Dds *, int);
    int surface_allocate(int, int, int);
    void f495370(int);
    void f495640(void *, int, int, int, int, int, int);
    void f495960();
    void f496340(void *, int, int, unsigned char);
    void f496560(void *, int, int, unsigned char);
    void f496880(void *, int, int, unsigned char, unsigned char);
    void f496c10(void *, int, int, unsigned char, unsigned char);
    void f496f70(void *, int, int, unsigned char);
    void f497270(int, int, int, int, int);
    void f49b680();
    void net_close();
    void ring_queue_free();
    void script_window_destroy();
    void f4e9d90();
    void f531030();
};

struct E1Pl : Surf {
    void f43abd0(void *, void *, int, int, int, int);
};

struct E1Rg {
    void display_blit_dirty_rects(Blit *);
};

struct E2Dg {
    char * f4c9920();
};

struct __attribute__((aligned(8))) E2Gm {
    unsigned char base000[143564];
    void f483fe0(char, char, char);
char lom_gap_0[25380]; };

struct E2Mp {
    int f4a61e0(int, int);
};

struct E2Ub {
    int * dialog_background_image();
};

struct E2WnA {
    int f48dd30(int, int, int);
};

struct E2WnC {
    int f46c700(int, int, int);
};

struct E2WnD {
    void ui_selection_box_mouse(int, int, int);
};

struct E3Dl {
    LOMX_D_E3Dl
    virtual int vs0();
    virtual int vs1();
    virtual int vs2();
    virtual int vs3();
    virtual int vs4();
    virtual int vs5();
    virtual int vs6();
    virtual int vs7(int);
    unsigned char pad004[424];
    int k1ac;
    char field1b0[212];
    Surf inner;
    unsigned char pad2a4[131080];
    int f202ac;
    int f202b0;
    int f202b4;
    unsigned char pad202b8[8];
    int f202c0;
    int f202c4;
    unsigned char pad202c8[4];
    void f519980();
    int map_view_alloc_vertex_grid();
    void map_view_get_light_level_range(int *, int *);
    char f51b4e0(int, int);
    void map_view_enum_bad_faces(GameScript *, unsigned int, int *);
    int f51b2d0(void *, void *, void *);
    void map_view_enum_bad_faces(GameScript *, ScriptValue);   
};

struct __attribute__((aligned(8))) E3Pl {
    LOMX_D_E3Pl
    char field000[8];
    void f491af0();
char lom_gap_0[8]; };

struct E3S1 {
    void ring_queue_init(int, int);
};

struct E3S2 {
    int unit_type_table_alloc(int);
};

struct E3S5 {
    void f4c98c0();
};

struct E3Sg {
    int field000;
    unsigned char pad004[1020];
    void f530390();
};

struct E3Sl {
    int f0;
    unsigned char pad004[740];
    int m2e8;
    unsigned char pad2ec[276];
    int f52c720(int);
    int f4c3980();
};

struct E3Snd {
    LOMX_D_E3Snd
    int field000;
    int field004;
    int field008;
    int field00c;
    char name[260];
    void *items;
    void *stk;
    void f4f5440();
};

struct E4Kx {
    unsigned char pad000[304];
    int f130;
    int f134;
    char s138[4];
    unsigned char pad13c[96];
    int f19c;
    unsigned char pad1a0[800];
    char s4c0[32];
    char s4e0[260];
    int w5e4;
    void ui_create_ingame_message_box(int);
    void f4b2d60();
    void f4b2df0();
};

struct FP3 {
    int off;
    int type;
};

struct Fnt {
    LOMX_D_Fnt
    void *field000;
    int adv;
    int field008;
    int sp;
    unsigned char field010[7168];
    unsigned char pad1c10[4];
    void f47eb90(unsigned int, int, int);
    int font_collect_letters(int, int, char *);
    int font_line_break_length(char *, int);
    void f47ef90(int, int);
    int f47f420(const char *, int, int, int);
};

struct Font {
    int field000;
    int field004;
    int off;
    int fc;
    int font_text_width(char *, int);
    void f47f0a0(Surf *, unsigned char *, int, int, int, int, int);
    int font_line_break_length(const char *, int);
    void f47f230(void *, const char *, int *, int, int, int);
};

struct Font_2 : Font {
    void f47f230(void *, char *, int *, int, int, int);
    int font_line_break_length(const char *, int);
};

struct G10Bu {
    unsigned char pad000[1668];
    char lom_gap_0[228]; void *field684;
    G6Dds *surf;
    char field68c[141672];
    char lom_gap_1[620]; int on;
    void f504c30();
};

struct __attribute__((aligned(8))) G10Cl {
    unsigned char pad000[143036];
    char lom_gap_0[820]; int field22ebc;
    char lom_gap_1[4]; int field22ec0;
    char lom_gap_2[4]; unsigned char pad22ec4[8];
    int field22ecc;
    int field22ed0;
    void f4fe020();
    void f4fe180();
};

struct G10E4 {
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
    virtual int v16(int *);
    unsigned char pad004[74];
    short field04e;
    void *recs;
    char field054[4];
    void *field058;
    void f50cc70();
};

struct G10Fd {
    unsigned char pad000[152344];
    char lom_gap_0[1440]; int cur;
    char lom_gap_1[4]; unsigned char pad2531c[636];
    char lom_gap_2[300]; int field25598;
    unsigned char pad2559c[4];
    char *tab;
    int f4ffdd0();
};

struct G5Win2 {
    void f48dc80(int, unsigned int, int);
    void dialog_item_set_focus(int);
    int dialog_on_key(int, int);
    int dialog_contains_point(int, int, int, int);
    unsigned int dialog_item_hit_test(unsigned int, int, int, int);
    int f48e470(int, unsigned int, int);
    int dialog_open(int);
    void dialog_set_x(int);
    void dialog_set_y(int);
    void * dialog_item_at(int);
    void f48dbf0(int, unsigned int, int);
    int f48dd30(int, unsigned int, int);
    int dialog_item_on_key(int, int);
    int dialog_open_nested();
    void * dialog_item_bounds(void *);
    int dialog_bounds_at(void *, int, int);
    void * dialog_bounds(void *);
    int dialog_close(int);
    void * dialog_background_image();
    void dialog_item_draw(int *, int);
    void dialog_paint(Surf *);
    void f48f230(int, int);
    void dialog_redraw_items(int, int);
    void dialog_set_position(int, int);
};

struct G10Fn : G5Win2 {
    int dialog_contains_child(unsigned int);
    void dialog_set_focus_item(int);
    int dialog_set_position(int, int);
};

struct G10Lh {
    void f4903e0();
};

struct G10Lr {
    unsigned char pad000[28];
    char lom_gap_0[28]; G10Rc *arr;
    unsigned char pad020[4];
    char lom_gap_1[4]; int field024;
    void f4fbe20();
    void f4fbc50(int);
};

struct G10Ps {
    unsigned char pad000[368];
    int k170;
    unsigned char pad174[68];
    int mode;
    unsigned char pad1bc[143592];
    int sel;
    unsigned char pad232a8[9120];
    int f502e40();
    void f502eb0(int, int, int, int);
    void f500f40(int, int, int);
    void f501200(int, int, int);
};

struct G10Rw {
    G10Rc * dialog_bounds(G10Rc *);
    void dialog_paint(void *);
    void dialog_redraw_items(unsigned long, int);
    G10Rw * dialog_item_at(int);
    G10Rc * dialog_item_bounds(G10Rc *);
};

struct G10Sl2 {
    LOMX_D_G10Sl2
    int field000[22];
    Surf field058;
    int field078[2];
    int dialog_allocate_items(int);
    void dialog_clear_items();
    int dialog_has_items();
    void dialog_destroy_items();
    int dialog_set_info(int, int, int, int, int, int, int, int, int, int, int);
    int dialog_add_blank_item();
    int dialog_set_item(int, unsigned int, int, int, int, int, int, int, int, int);
    int dialog_add_item(unsigned int, int, int, int, int, int, int, int, int);
    void * dialog_find_widget_at(int, int, int *, int);
    void dialog_free_items();
    int dialog_item_at(int);
    int * dialog_background_image();
};

struct G10Sm {
    void cursor_show_system();
};

struct __attribute__((aligned(8))) G10Wc {
    unsigned char pad000[620];
    char lom_gap_0[212]; unsigned hwnd;
    void f500bb0();
};

struct G11Gr {
    LOMX_D_G11Gr
    ~G11Gr(); virtual void scalar_dtor_slot(unsigned);
    unsigned char pad004[416];
    int field1a4;
    int field1a8;
    int field1ac;
    int field1b0;
    int field1b4;
    unsigned char pad1b8[36];
    int field1dc;
    int field1e0;
    int field1e4;
    int field1e8;
    int field1ec;
    int field1f0;
    int field1f4;
    int field1f8;
    int field1fc;
    int field200;
    unsigned char pad204[16];
    int field214;
    int field218;
    int field21c;
    int f220;
    unsigned char pad224[8];
    int ox[9];
    int oy[9];
    int field274;
    int field278;
    int field27c;
    int field280;
    Surf pl;
    unsigned char pad2a4[131072];
    int field202a4;
    int field202a8;
    void **rows;
    unsigned char pad202b0[24];
    int field202c8;
    void f5185a0();
    int f518630(int, int, int, int, int, int);
    int f518690(int, int, int, int, int, int);
    int f5186f0(int, int, int, int, int, int);
    int f518750(int, int, int, int, int, int);
    int f5187b0(int, int, int, int, int, int);
    int f5188a0(int, int, int, int, int, int);
    int f518970(int, int, int, int, int, int);
    int f518a50(int, int, int, int, int, int);
    int f518580(int);
};

struct G11Gr_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2(int);
    unsigned char pad004[468];
    int field1d8;
    int f1dc;
    unsigned char pad1e0[4];
    int field1e4;
    int field1e8;
    int field1ec;
    int field1f0;
    unsigned char pad1f4[8];
    int field1fc;
    int field200;
    int field204;
    int field208;
    unsigned char pad20c[20];
    int f220;
    unsigned char pad224[4];
    int field228[9];
    int field24c[9];
    unsigned char pad270[16];
    int field280;
    int f284;
    unsigned char pad288[131104];
    void **field202a8;
    int field202ac;
    unsigned char pad202b0[12];
    int field202bc;
    int field202c0;
    int f202c4;
    int field202c8;
    int f518540(int);
    int f518b20(int, int, int, int);
    int f518ba0(int, int);
    int f518c50(int, int, int);
    void tri_draw_textured_lit(int, void *, void *, void *, int);
    void view_scroll_blit(char);
    int view_blit_dirty_rects(E1RL *);
    int f5192d0(char);
    int f519480(int);
    void f5195c0(char);
    int f518ba0(int, int, int, int, int, int, int, int);   
};

struct G11Rs2 {
    int field000;
    int field004;
    int field008;
    int *tab;
    int field010;
    char lom_gap_0[4]; int field014;
    char lom_gap_1[4]; int field018;
    char lom_gap_2[4]; int field01c;
    char lom_gap_3[4]; int field020;
    char lom_gap_4[4]; int field024;
    char lom_gap_5[4]; int field028;
    int field02c;
    int field030;
    char lom_gap_6[4]; int field034;
    char lom_gap_7[4]; int field038;
    char lom_gap_8[4]; int field03c;
    char field040[276];
    int *arr;
    int field158;
    void f508b00();
    G11Rs2 * f508ab0();
    void f508af0();
};

struct __attribute__((aligned(8))) G11Vw {
    unsigned char pad000[420];
    char lom_gap_0[4]; int ox;
    int oy;
    unsigned char pad1ac[4];
    int vx;
    int vy;
    unsigned char pad1b8[52];
    int field1ec;
    int field1f0;
    unsigned char pad1f4[8];
    int ex;
    int ey;
    void f51ab90();
};

struct G12Bt {
    unsigned char pad000[1024];
    int f52b640(int);
    int sel_select_city(int);
    int sel_select_building(int);
    int sel_select_terrain_sprite(int);
    void f52b6f0(int, int);
    int selection_clear();
    int f52bd30(int);
    void f52c0c0(int, int, int, int, int);
    unsigned int sel_get_current_unit_mask();
    EntR * sel_find_current_army();
    void f530440(EntR *);
};

struct G1DLink {
    unsigned char pad000[28];
    int field01c;
    unsigned char pad020[8];
    int field028;
    unsigned char pad02c[34];
    short field04e;
    void *recs;
    unsigned char pad054[4];
    void *field058;
    int field05c;
    void f50cb40(void *);
};

struct __attribute__((aligned(8))) G2Rec430460 {
    int field000;
    char lom_gap_0[4]; int field004;
    char lom_gap_1[4]; int field008;
    char lom_gap_2[4]; int rc;
    char lom_gap_3[4]; int field010;
    int field014;
    int field018;
    int r1c;
    int field020;
    char lom_gap_4[4]; int field024;
    G2Rec430460 * f430460(void *);
};

struct __attribute__((aligned(8))) G2cGuid {
    int field000;
    char lom_gap_0[4]; int field004;
    char lom_gap_1[4]; int field008;
    char lom_gap_2[4]; int field00c;
};

struct G2rE {
    unsigned char base000[40];
    int field028;
    int stamp;
    unsigned char pad030[28];
    unsigned f50ce50(int);
    int f50cf40();
    void f50cff0();
};

struct __attribute__((aligned(8))) G2sSurf {
    unsigned char pad000[1668];
    char lom_gap_0[228]; int surf;
    int f43b7b0(LOM_VPI);
};

struct __attribute__((aligned(8))) G3CImpKey10 {
    int id;
    char lom_gap_0[4]; int id_004;
    int f46ba90();
    int f46bab0();
    int remap_bounds(int *, int, int);
    int f4304e0();
    int f4304f0();
    unsigned int f430560();
    int crop_clipped_bounds(int *, int, int);
    int remap_draw(LOM_VPI, int, int, int, int);
    unsigned int f493f80();
    int * f49cc10(int *, int, int);
    int ui_selection_box_width();
    int ui_selection_box_height();
    int ui_slider_bar_width();
    int ui_slider_bar_height();
};

struct G3JHub {
    void display_restore_primary();
};

struct G3MEnt {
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
    virtual int side();
    unsigned char pad004[24];
    int location;
    unsigned char pad020[46];
    short field04e;
    Slot *slots;
    unsigned char pad054[4];
    int field058;
    int f50cc20();
};

struct __attribute__((aligned(8))) G3NTick {
    int field000;
    int field004;
    unsigned char pad008[4];
    int field00c;
    unsigned char pad010[1164];
    char lom_gap_0[4]; int f49c;
    char lom_gap_1[4]; int f4a0;
    char lom_gap_2[4]; unsigned char pad4a4[8];
    char lom_gap_3[8]; unsigned char arr[12];
    char lom_gap_4[12]; unsigned char pad4b8[288];
    char lom_gap_5[288]; unsigned char cur2[8];
    char lom_gap_6[8]; int field5e0;
    void f462d70(int);
    void f462e50(int);
    void f462de0(int);
};

struct G3SResB {
    LOMX_D_G3SResB
    int kind;
    G3USub *sub;
    int graphic_width() __asm__("__ZN6G6ImpQ13graphic_widthEv");
    int graphic_height() __asm__("__ZN6G6ImpQ14graphic_heightEv");
    int graphic_bounds(void *, int, int) __asm__("__ZN5G6Imp14graphic_boundsEP6G5Rectii");
    unsigned f493520();
    void f4935a0(int);
    int graphic_draw(Surf *, int, int, int, int);
    void graphic_slot_release();
};

struct G4CRs {
    int f47b920(int, int, int);
};

struct G5Cell2 {
    signed char * net_option_at(int);
};

struct G5CellB {
    int f4b1e40(int);
};

struct G5CellP {
    void f489960();
};

struct __attribute__((aligned(8))) G5Gs11 {
    unsigned char base000[143564];
    int f481c20(int *);
    int f481e40(int *);
    void f482800(char *);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G5GsAL {
    unsigned char base000[143564];
    int f488610();
    int f4eede0(char *);
char lom_gap_0[25380]; };

struct G5GsAT {
    unsigned char base000[620];
    void *hwnd;
    void *hdlg;
    void *haccel;
    unsigned char pad278[5760];
    int field18f8;
    unsigned char pad18fc[4];
    int field1900;
    unsigned char pad1904[976];
    unsigned char smkh[4];
    int smkOn;
    unsigned char pad1cdc[135640];
    unsigned field22eb4;
    int *field22eb8;
    unsigned char pad22ebc[8];
    unsigned field22ec4;
    int field22ec8;
    unsigned char pad22ecc[4];
    int field22ed0;
    int field22ed4;
    int field22ed8;
    unsigned char pad22edc[964];
    int sel;
    unsigned char pad232a4[744];
    int kind[1];
    unsigned char pad23590[7612];
    int field2534c;
    unsigned char pad25350[728];
    int field25628;
    unsigned deadline;
    unsigned char pad25630[424];
    int slots[4][50];
    unsigned char pad25af8[17156];
    int f29dfc;
    unsigned char pad29e00[112];
    unsigned char field29e70[2108];
    unsigned char pad2a6ac[142576];
    int f4d39c;
    int f489ff0();
    void f4fe030();
    void f4fe1b0();
    int f489b50(unsigned int);
    int f48a1b0();
    void f48a450(int *);
    void f4ffa80();
    int f4ffdd0();
    void f4fffc0(int);
};

struct __attribute__((aligned(8))) G5GsAV {
    unsigned char base000[19912];
    char lom_gap_0[11596]; int field4dc8;
    unsigned char pad4dcc[123648];
    int f51ba70();
    int f417890();
    void f480060(int);
    void f48a0e0();
char lom_gap_1[13784]; };

struct __attribute__((aligned(8))) G5GsC {
    unsigned char base000[143564];
    int f483ed0();
    void f4828d0(unsigned char, int);
    void f483120(char *);
    int f483e70(unsigned int *);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G5GsK {
    unsigned char base000[143564];
    void f483cd0();
    void f483cf0();
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G5GsO {
    unsigned char base000[143564];
    int f483d30(int, int);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G5GsP {
    unsigned char base000[143564];
    int f483f30(int *);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G5GsQ {
    unsigned char base000[143564];
    int f484090(LOM_VPI);
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G5GsR {
    unsigned char base000[143564];
    int f484220();
    void f481f10();
char lom_gap_0[25380]; };

struct __attribute__((aligned(8))) G5GsW {
    unsigned char base000[143564];
    int f484a20(char *);
char lom_gap_0[25380]; };

struct G5ImpO {
    int field000;
    int field004;
    int field008;
    unsigned fl;
    int field010;
    int field014;
    void button_set_pressed(int);
    void f4958e0();
#ifdef __LP64__
                   
#endif
};

struct G5ImpP {
    int field000[4];
    int field010;
    unsigned char pad014[36];
    int f497b00(int, int);
    void edit_box_set_focused(int);
};

struct G5NetR {
    int net_count_active_computers();
};

struct G5Obj1 {
    void f4f5f40();
    void f43b930();
    void f4f5d10();
};

struct G5Obj2 {
    void *head;
    void polymorph_table_clear();
    void f43ba50();
    void f52b250();
    int polymorph_table_load(void *);
    int polymorph_table_save(void *);
};

struct G5Obj3 {
    int f4b1e60(void *, void *, int);
};

struct G5ObjU {
    LOMX_D_G5ObjU
    int field000;
    int field004;
    int field008;
    int ac;
    int field010;
    void f4983a0(int, int, int, int);
    void f4983c0(int, int);
};

#pragma pack(push, 1)
struct G5Pk7 {
    LOMX_D_G5Pk7
    int vt;
    unsigned char kind;
    unsigned char pad005[2];
    unsigned char field007;
    unsigned char pad008[13];
    int field015;
    int field019;
    int w1d;
    char rest[235];
    void f48c050();
    int f48c2b0();
    unsigned f48c960();
    int f48cca0();
    int f48c860();
    void f48c9e0();
    unsigned int f48cb80();
};
#pragma pack(pop)

struct G5PkD {
    int f48a680();
};

struct G5PkL {
    void f48c9e0();
    unsigned f48cb80();
    int f48cbf0(int);
    void * f48c2b0();
};

struct G5PlC {
    void player_set_controller(int);
};

struct G5XferB {
    unsigned char pad000[16];
    int field010;
    char field014[19224];
    SNet *net;
    char * f4b9570(unsigned char, short);
    int f4b9610(LOM_VPI);
    void f4b6f20();
    int net_send_file_compressed(int, int, int);
    void f4b7760(int, int, int);
};

struct G5XferD {
    int net_send_file_compressed(int, int, int);
};

struct G5XferE {
    unsigned char pad000[8];
    Prog *prog;
    unsigned char pad00c[19232];
    Net *net;
    void f4b7760(int, char, int);
};

struct G6Adv {
    ~G6Adv(); virtual void scalar_dtor_slot(unsigned);
    int field004;
    int field008;
    int ac;
    int field010;
    int field014;
    int field018;
    void *a1c;
    unsigned char pad020[8];
    unsigned char f28;
    unsigned char pad029[3];
    unsigned visible;
    int field030;
    unsigned char pad034[8];
    void *pal;
    void f49cc80(int *);
    int * imp_player_get_surface();
    int f49e700(int, int);
    int * f49cc10(int *, int, int);
    unsigned int f49cd80(unsigned int, unsigned int, int, int, int);
    void imp_player_blit(Surf *, int, int, int, int);
    void f49d880();
    int * imp_player_render_to_scratch();
    int f49e070(G6Adv *, int, int, int, int, int);
};

struct G6Dds {
    virtual int __stdcall v0();
    virtual int __stdcall v1();
    virtual int __stdcall Release();
    virtual int __stdcall v3();
    virtual int __stdcall v4();
    virtual int __stdcall Blt(void *, G6Dds *, void *, int, void *);
    virtual int __stdcall v6();
    virtual int __stdcall v7();
    virtual int __stdcall v8();
    virtual int __stdcall v9();
    virtual int __stdcall v10();
    virtual int __stdcall v11();
    virtual int __stdcall v12();
    virtual int __stdcall v13();
    virtual int __stdcall v14();
    virtual int __stdcall v15();
    virtual int __stdcall v16();
    virtual int __stdcall v17();
    virtual int __stdcall v18();
    virtual int __stdcall v19();
    virtual int __stdcall v20();
    virtual int __stdcall GetPixelFormat(void *);
    virtual int __stdcall GetSurfaceDesc(void *);
    virtual int __stdcall v23();
    virtual int __stdcall v24();
    virtual int __stdcall Lock(void *, void *, int, int);
    virtual int __stdcall v26();
    virtual int __stdcall v27();
    virtual int __stdcall v28();
    virtual int __stdcall v29();
    virtual int __stdcall v30();
    virtual int __stdcall v31();
    virtual int __stdcall Unlock(void *);
};

struct G7Bb {
    unsigned char pad000[19244];
    SNet *field4b2c;
    char field4b30[156];
    unsigned w4bcc;
    void net_post_checksum_packet(int, int);
};

struct __attribute__((aligned(8))) G7GsB {
    unsigned char base000[143564];
    int net_send_options_packet();
    void f4b7b10(int, int);
    int net_post_assign_leader_packet(int, int);
    void player_send_set_name(int, char *);
    void f461020(int *);
    int f483010(char *, void *, char *);
    int f483c50(int);
    void f483cd0();
    void f483cf0();
    void f4b79e0(int, int);
    int net_post_guid_table_packet();
char lom_gap_0[25380]; };

struct G7Nb {
    void f4b4200();
};

struct __attribute__((aligned(8))) G7Pk {
    unsigned char pad000[304];
    char lom_gap_0[224]; int w130;
    int w134;
    char s138[1];
    unsigned char pad139[3];
    void net_send_chat_packet();
};

struct G7ZSl {
    unsigned char pad000[40];
    char lom_gap_0[24]; void **arr;
    int field02c;
    char lom_gap_1[4]; int field030;
    void f4a6850();
    void sprite_zorder_draw_all(int);
};

struct G8Cq {
    int f0;
    unsigned char pad004[216];
    int run;
    unsigned char pad0e0[484];
    int f2c4;
    void f4b8ba0(G5Pk7 *);
    void f4b7e20();
};

struct SNet {
    LOMX_D_SNet
    virtual void * v0(int);
    virtual void v1();
    virtual int create_game(char *);
    virtual int join_game(int);
    virtual int modem_create(char *);
    virtual int modem_dial(char *);
    virtual int v6();
    virtual int v7();
    virtual int select_provider(int);
    virtual void v9();
    virtual int v10(void *, void *);
    virtual int v11(char *, void *, char *);
    virtual void v12();
    virtual void v13();
    virtual void v14(char *);
    virtual void v15();
    virtual int v16();
    virtual void v17();
    virtual int enum_providers();
    virtual void v19();
    virtual void v20();
    virtual int v21(char *);
    virtual void lock_game();
    virtual int v23(int);
    virtual void v24();
    virtual int get_provider_bg(int);
    virtual void set_provider_bg(int, int);
    virtual int get_provider_tex(int);
    virtual void set_provider_tex(int, int);
    unsigned char pad004[200];
    char lom_gap_0[12]; char cc;
    unsigned char pad0cd[3];
    int field0d0;
    int field0d4;
    int field0d8;
    unsigned char pad0dc[4];
    char title[29];
    char field0fd;
    unsigned char pad0fe[2];
    int num_computers;
    char path[260];
    char b208[188];
    int field2c4;
    char b2c8[164];
    int num_games;
    char b370[16];
    int field380;
    int field384;
    int field388;
    unsigned char pad38c[4];
    int field390;
    int field394;
    int * net_computer_slot_by_id(int);
    int net_local_computer_id() __asm__("__ZN3G8N21net_local_computer_idEv");
    int a();
    int f46fe60(int);
    void f4b69a0(const char *, int, int);
    void net_send_file_compressed(int, int, int);
    int net_count_active_computers();
    int f4b80f0(int);
    int f4b8ba0(char *);
    void f5047d0(const char *);
};

struct Net : SNet {
    LOMX_D_Net
    unsigned char pad398[336];
    void f44a000();
    char * f44a030(const char *);
    void f4b6870();
    void f4b7870();
    int f4b7940(int);
    void f4b7b90(int);
    char * net_game_name_at(int);
    int net_add_provider_name(const char *);
    int net_add_game_name(const char *);
    void net_interface_cleanup();
    char * net_provider_name_at(int);
    char * net_computer_name_at(int);
    Net * m449f70();
    Net * m449fd0(unsigned int);
    int m44a010(unsigned int);
    int netsession_select_tcp_provider();
    int netsession_close();
    int netsession_create_player_host(const char *);
    int m44a2f0(int);
    int netsession_lobby_connect(char);
    int netsession_enum_providers();
    void m44a820(int, int);
    int m44a840(const char *, const G2cGuid *, const char *);
    int m44a910();
    int netsession_is_disconnected();
    void netsession_cleanup();
    const char * netsession_error_name(int);
    int netsession_select_provider(int);
    void netsession_get_network_computers();
    void netsession_log_unhandled_message(void *);
    void netsession_enum_sessions();
    int netsession_receive_message(void *);
    int netsession_send_message(char *, int);
    void f4b66c0();
    Net * net_interface_scalar_dtor(unsigned char);
    void f4b6900(char *, int);
    void f4b69a0(const char *, int, int);
    void f4b69e0();
    void net_clear_player_wait_bit(int);
    int * net_computer_slot_by_id(int);
    int net_count_active_computers();
    char f4b7930();
    int net_local_computer_id();
    void f4b7e20();
    void f4b7f90();
    int net_set_local_computer_name(const char *, int);
    int f4b80f0(int);
    void f4b8b80();
    void f4b8b90();
    int net_find_computer_slot(int);
    void f5047d0(const char *);
    void f51bc30();
};

struct __attribute__((aligned(8))) G8N3 {
    unsigned char base000[4];
    char lom_gap_0[4]; char field004[252];
    char lom_gap_1[12]; int field100;
    char field104[652];
    int cur;
    void f4b7f90();
    int *net_computer_slot_by_id(int);  
    int net_local_computer_id();  
};

struct G8Rm {
    unsigned char base000[143564];
    unsigned char pad230cc[472];
    int f232a4;
    int f48a400();
    int f48a340();
    int f48a450(int *);
    void f4ffed0();
    void f52cef0(int, int);
};

struct G8Z2 {
    void net_handle_checksum_packet(int *);
};

struct G9Ui {
    void f4d5bc0(char *);
    void f4d5b70(char *);
};

struct Game_3 {
    unsigned char pad000[20584];
    unsigned char pl[120896];
    void f487ed0(int, int);
};

struct Grid {
    unsigned char pad000[64];
    int field040;
    int field044;
    int f45a410(int *, int *);
    int f45a830(int *, int *);
    int f45ac40();
};

struct Imp_2 {
    LOMX_D_Imp_2
    virtual void va();
    virtual void vb();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(int, int, void *);
    virtual void v6(int, int);
    unsigned char pad004[48];
    unsigned fl;
    void *field038;
    char field03c[4];
    unsigned char *field040;
    unsigned char pad044[8];
    float field04c;
    unsigned char pad050[4];
    int field054;
    void *field058;
    int i5c;
    int field060;
    int field064;
    unsigned char pad068[4];
    int i6c;
    void f4f2da0();
    void f4f3130();
    void f4f3240(int, unsigned short);
    int f4f34c0();
    int f4f3550();
    int imp_sprite_play_once();
    int imp_sprite_play_chain();
    void * imp_sprite_delete(unsigned char);
    void f4f2d40();
    unsigned short imp_sprite_current_frame_index();
    void f4f2f50(int, int);
    void f4f2f70(unsigned int);
    void imp_sprite_set_frame(unsigned int, unsigned short);
    void imp_sprite_set_sequence(unsigned short, int, unsigned short);
    void f4f3110(unsigned short);
    void f4f31f0(int, unsigned short, int, unsigned short);
    void f4f3220(int, unsigned short, int);
    int imp_sprite_advance_frame(float);
    int imp_sprite_retreat_frame(float);
    int imp_sprite_tick_by_time();
    int imp_sprite_play_wrap_forward();
    int imp_sprite_play_wrap_backward();
    int f4f35a0();
    void f4f3640();
    unsigned int imp_sprite_direction_frame();
    void f4f36d0(int *);
    void f4f36f0(int *);
    void imp_sprite_set_box_around_point(int, int);
};

struct Lnk {
    Lnk *next;
    int dialog_close(int);
};

struct LockDDS {
    virtual int __stdcall d_dtor();
    virtual int __stdcall v1();
    virtual int __stdcall v2();
    virtual int __stdcall v3();
    virtual int __stdcall v4();
    virtual int __stdcall v5(int, int, int *, int, int *);
    virtual int __stdcall v6();
    virtual int __stdcall v7(int, int, int, int *, int);
    virtual int __stdcall v8();
    virtual int __stdcall v9();
    virtual int __stdcall v10();
    virtual int __stdcall v11();
    virtual int __stdcall v12();
    virtual int __stdcall v13();
    virtual int __stdcall v14();
    virtual int __stdcall v15();
    virtual int __stdcall v16();
    virtual int __stdcall v17();
    virtual int __stdcall v18();
    virtual int __stdcall v19();
    virtual int __stdcall v20();
    virtual int __stdcall v21();
    virtual int __stdcall v22();
    virtual int __stdcall v23();
    virtual int __stdcall v24();
    virtual int __stdcall lock(int, void *, int, int);
    virtual int __stdcall v26();
    virtual int __stdcall v27();
    virtual int __stdcall v28();
    virtual int __stdcall v29();
    virtual int __stdcall v30();
    virtual int __stdcall v31();
    virtual int __stdcall unlock(void *);
};

struct Name {
    int size;
    int flags;
    char *shortName;
    char *longName;
};

struct Net_2 {
    LOMX_D_Net_2
    unsigned char base000[40];
    char cs[24];
    int field040;
    unsigned char pad044[40];
    unsigned char field06c[160];
    int *field10c;
    int field110;
    int field114;
    void f4372e0();
    int ai_add_best_eta_attack_request(int, int, int, unsigned int);
    void ai_add_closest_army_request(int, int, int, int, int, int);
    int f4378f0();
    void f437fb0(int **);
    void ai_add_closest_army_request(void *, int, ScriptValue, ScriptValue);   
};

struct OhdTS {
    char field000[20];
    void f50ce40();
};

struct __attribute__((aligned(8))) OhdTsp3 {
    unsigned char base000[28];
    char lom_gap_0[28]; int field01c;
    char lom_gap_1[4]; char field020[16];
    char lom_gap_2[16]; unsigned flags;
    char lom_gap_3[4]; unsigned char pad034[20];
    char lom_gap_4[20]; int field048;
    int f50f7b0(int *);
    void f5108f0(unsigned int);
    void h();
    int f50fe80();
    int f5102e0(int, int, int, int, int);
};

struct Pix2 {
    unsigned char pad000[1668];
    void *surf[1];
    char pp[636];
    int s904;
    unsigned char s908;
    unsigned char pad909[3];
    int s90c;
    unsigned char s910;
    unsigned char pad911[3];
    int s914;
    unsigned char s918;
    char field919;
    unsigned short m91a;
    unsigned short m91c;
    unsigned short m91e;
    int rgb_to_pixel16(int, int, int);
    void pixel16_to_rgb(int *, int *, int *, short);
    void display_detect_pixel_format(int);
    int f511630(unsigned char *, unsigned char *);
};

struct RecB : G12Bt {
    int f52bb10(int, int);
};

struct Reg50 {
    void m(int, int, void *);
    void reg(int *);
};

struct Res {
    unsigned char base000[432];
    int field1b0;
    int field1b4;
    int field1b8;
    unsigned char pad1bc[143060];
    GameScript *field23090;
    unsigned char pad23094[8836];
    void *head;
    unsigned char ui[16];
    unsigned char pad2532c[628];
    void *tab;
    unsigned char pad255a4[160];
    void f481800();
    int f4f07c0(void *);
    int f503040(int);
    void f503220(int);
    void f5057a0(GameScript *, unsigned int, int *);
    void display_restore_primary();
    void edit_mode_set(int);
    void f4f6670(void *);
    void f4fe590();
    int f4fed50();
    int f4ffdd0();
    void f5000d0();
    void f500bb0();
    void f500bf0(int, int);
    int f502bd0();
    int f502e40();
    int f502eb0(int, int, int, int);
    void f504b80();
    void f504c30();
    void f5057a0(GameScript *, ScriptValue);   
};

struct Self64 {
    unsigned char base000[76];
    unsigned f50c430();
};

struct Self65 {
    unsigned char base000[76];
    unsigned f50c500();
};

struct Self66 {
    unsigned char base000[76];
    unsigned char pad04c[16];
    int f5c;
    void f50c830();
};

struct Self67 {
    unsigned char base000[76];
    unsigned char pad04c[2];
    short f4e;
    int f50;
    unsigned char pad054[4];
    int f58;
    unsigned char pad05c[4];
    int f50d930(void *);
};

struct Self68 {
    unsigned char base000[76];
    __int64 f50fe80();
};

struct Sigs {
    LOMX_D_Sigs
    ~Sigs(); virtual void scalar_dtor_slot(unsigned);
    virtual void v1();   
    virtual int v2(char *);   
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();   
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual int v11(int, int, int);   
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual int v15();   
    virtual int v16();   
    virtual int v17();   
    virtual int v18();   
    virtual int v19();   
    virtual int v20(int, int);   
    virtual int v21(void *);   
    int field004;
    int field008;
    int ic;
    void *field010;
    void *field014;
    int field018;
    int i1c;
    int field020;
    void *field024;
    unsigned char pad028[48];
    int f58;
    unsigned char pad05c[24];
    int f74;
    unsigned char pad078[796];
    int field394;
    int f4eb280();
    void f4eb500(int, int);
    void * del_dtor(int);
    Sigs * f4eab10();
    int f4eab70(void *, int, int, int);
    int net_sigs_wait_new_game_ack();
    void f4eacf0();
    int f4ead10();
    int net_sigs_load_procs();
    int net_sigs_unload();
    void net_sigs_game_close();
    int net_sigs_poll_connect_status();
    int net_sigs_receive_tcp(char *, int, int *);
    void f4eb210(int, int, int);
    int net_sigs_connection_status();
    int net_sigs_player_count();
    int net_sigs_my_player_number();
    int net_sigs_player_name(char *, unsigned int, int);
    int net_sigs_end_monitor_thread(void **);
};

struct Slider {
    LOMX_D_Slider
    int field000;
    int field004;
    int field008;
    int xc;
    int field010;
    int dim[6];
    void *a2c;
    void *field030;
    void *sp[6];
    Dood2 *b4c[6];
    int field064;
    int field068;
    int i6c;
    __attribute__((packed)) double sc;
    int base[6];
    int qy[6];
    int ia8;
    int iac;
    int field0b0[7];
    int tot;
    int id0;
    unsigned flags;
    unsigned char rec[96];
    int out[6];
    int fx;
    int fy;
    void f4eb680(int, int);
    void ui_slider_bar_set_segment_widths(int *);
    void ui_slider_bar_compute_edges();
    int ui_slider_bar_mouse(int, int, int);
    void f4eba40(Surf *, int, int);
    int f4ebdf0(int, int);
    int ui_slider_bar_drag_divider(int, int);
    int ui_slider_bar_hit_divider(int, int);
    void ui_slider_bar_run_callback(int, int, int);
    int ui_slider_bar_width();
    int ui_slider_bar_height();
};

struct Slots {
    unsigned char pad000[19244];
    SNet *field4b2c;
    int field4b30;
    int field4b34[16];
    int field4b74[16];
    unsigned char pad4bb4[92];
    int w4c10;
    void f4b4570();
    int net_assign_leader(int, int);
    void f4b6fc0(int);
    void net_resync_player_setup();
    int f4b8020(int, int);
    int net_get_computer_guid(int, int *);
    int net_post_set_controller_packet(int, int);
    int f4b6030(int);
    int net_close();
    void f4b6bb0(int, int);
    void f4b6f50(int);
    void f4b6f70();
    void net_clear_player_wait_bit(int);
    int net_count_players_with_leader();
    void f4b7f90();
    int f4b8e80(int *);
    int f4b9210(int *);
    unsigned int f4b9870();
};

struct Sn512 {
    int display_lock_render_buffer();
    void display_unlock_render_buffer(int);
};

struct Snd {
    unsigned char pad000[5044];
    void *i13b4;
    int sound_manager_init_directsound();
};

struct SndEnt {
    int id;
    unsigned char pad004[24];
};

struct SndObj {
    void *vt;
};

#include "types/sound_manager.h"

struct Surf_2 {
    virtual int __stdcall v0();
    virtual int __stdcall v1();
    virtual int __stdcall v2();
    virtual int __stdcall v3();
    virtual int __stdcall v4();
    virtual int __stdcall v5(int, int, int, int, int *);
    virtual void v6();
    virtual long __stdcall BltFast(int, int, void *, void *, int);
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual int __stdcall lock(void *, void *, int, int);
};

struct __attribute__((aligned(8))) T {
    LOMX_D_T
    unsigned char pad000[3324];
    char lom_gap_0[68]; int fieldcfc[5];
    void f4bfd40(int *);
};

struct T2 {
    unsigned char pad000[88];
    void *sub;
    void *alt;
    void * f50ed00();
};

struct T3 {
    unsigned char pad000[88];
    void *sub;
    int f511370();
};

struct T50c1a0 {
    unsigned char pad000[88];
    char lom_gap_0[88]; void *field058;
    void f50c1a0(int);
    void a(int);
};

struct T50c3e0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    unsigned char pad004[68];
    int field048;
    void f50c3e0();
    void a(int);
    void b(int);
};

struct T50c980 {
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
    virtual void v15();
    virtual int v16(int *);
    unsigned char pad004[44];
    char lom_gap_0[44]; unsigned flags;
    char lom_gap_1[4]; char field034[32];
    char lom_gap_2[32]; int field054;
    unsigned f50c980();
    int a();
};

struct T50cbc0 {
    char field000[78];
    char lom_gap_0[76]; short field04e;
    void *recs;
    char field054[4];
    void *field058;
    void f50cbc0();
};

struct T50d1a0 {
    unsigned char pad000[8];
    int *arr;
    void f50d1a0();
};

struct __attribute__((aligned(8))) T50d770 {
    unsigned char pad000[28];
    char lom_gap_0[28]; int field01c;
    char lom_gap_1[4]; char field020[40];
    char lom_gap_2[40]; int field048;
    char lom_gap_3[4]; char field04c[8];
    char lom_gap_4[8]; int field054;
    void f50d770();
    void * get_map();
};

struct T50d830 {
    void f50d830(void *);
    void g(int, int, int);
};

struct __attribute__((aligned(8))) T50dd70 {
    unsigned char pad000[28];
    char lom_gap_0[28]; int field01c;
    int f50dd70(int);
    void a(int);
};

struct T50dda0 {
    ~T50dda0(); virtual void scalar_dtor_slot(unsigned);
    int f50dda0(int);
    void a(int);
};

struct T50de90 {
    int f50de90(int *);
    int g(int, int);
    void k(int);
};

struct T50ecc0 {
    unsigned char pad000[72];
    char lom_gap_0[72]; int field048;
    char lom_gap_1[4]; char field04c[12];
    char lom_gap_2[12]; void *field058;
    int f50ecc0();
};

struct T511390 {
    T511390 * f511390(unsigned int);
    void d();
};

struct TSType {
    void f50dfd0(LOM_VPI, int);
    void f50dff0(LOM_VPI, int);
};

struct TSprite {
    unsigned char base000[40];
    char lom_gap_0[40]; int id;
    char lom_gap_1[4]; unsigned char pad02c[4];
    char lom_gap_2[4]; unsigned flags;
    char lom_gap_3[4]; unsigned char pad034[24];
    char lom_gap_4[24]; short s4c;
    short slot_count;
    Slot *slots;
    int ai;
    Entity *garrison;
    int saved_owner;
    int f50c7f0();
    void * army_find_champion_with_brain(void *);
};

struct Temple {
    unsigned char base000[4];
    unsigned char pad004[68];
    int field048;
    int f50f7e0(int);
};

struct Tsp {
    unsigned char base000[48];
    unsigned flags;
    char field034[36];
    void *field058;
    void f50ca10();
};

struct UiObj {
    int field000;
    int field004;
    int field008;
    int rc;
    int field010;
    int field014;
    void f430a40(int, int);
};

struct UiObj_2 {
    unsigned char pad000[100];
    char *arr;
    int field068;
    int field06c;
    int field070;
    void f468410(int, int);
};

struct UiObj_3 {
    void f47fe30(int, int, int);
    void f47fde0(int, int);
};

struct UiObj_4 {
    int cap;
    int field004;
    void *arr;
    int f50d140(void *);
};

struct UiObj_5 {
    int net_set_local_computer_name(char *, int);
};

struct UiObj_6 {
    char * graphic_get_selection_box(int);
};

struct UiObj_7 {
    void army_send_free_prisoners(int, int, int, int);
};

struct UiObj_8 {
    void f5007e0(int);
};

struct Ui_5d2d10 {
    int field000[10];
    void fini();
    void init();
};

struct W4a1B4800a0 {
    void f4800a0();
};

struct W4a2B48df90 {
    int f48df90();
};

struct W4a4B484050 {
    void f484050();
};

struct W4a4B5278d0 {
    void f5278d0(int, int);
};

struct W4c3B490290 {
    int dialog_set_position(int, int);
};

struct W4c4Mg {
    unsigned char base000[143564];
    void f482a20(int, int, int);
    int f4b9010();
    int f4829b0(int *);
};


extern G2cGuid g_54e810;
extern G2cGuid g_556898;
extern G2cGuid g_5568a8;
extern D1Bf g_573264[];
extern D1Bf g_573288;
extern Sigs *sigs_session;
extern Surf g_583288;
extern Surf g_5832a8;
extern G5Win2 *dialog_focused_item;
extern G5Win2 *g_583614;
extern Surf g_5836f8;
extern Blit *g_583730;
extern D4Zs net_xfer_zstream;
extern Sigs *g_58471c;
extern D1Bf *g_584aa8;
extern D1Dd *g_584ab4;
extern D2Sc *win_primary_surface[];
extern LockDDS *win_back_surface;
extern Surf_2 *g_585174;
extern G6Dds *g_585178;
extern D2Sm2 win_surface_descs[];
extern SndEnt g_5854fc[];
extern D2Sq smk_player;
extern Blit g_5a7a14;
extern Blit g_5a7aa4;
extern Font_2 *g_5a9dec;
extern Imp g_5a9e04;
extern SNet *network_session;
extern G5ObjU g_5d20a0;
extern Reg50 terrain_sprite_type_field_table;
extern Ui_5d2d10 g_5d2d10;
extern FP3 g_5d2d68[];
