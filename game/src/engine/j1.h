#pragma once
#include "../../include/lom/lp64.h"
#include "../../include/lom/lom.h"

struct J1FormTab {
    void *base;
    int count;
    void formation_table_dtor();
};

struct J1Gs453ac0 {
    void view_city_to_world();
};

struct __attribute__((aligned(8))) J1HelpRec {
    int f0;
    char lom_gap_0[4]; int checked;
    char lom_gap_1[4]; int f8;
};
struct J1HelpPanels {
    int cap;
    int cnt;
    J1HelpRec *p;
    int fl;
    int f486dd0();
};

struct J1NetClr {
    void f4b4ba0() __asm__("__Z15net_mask_4b4ba0P4G7Bb");
};
struct J1Gs4841b0 {
    int send_computers_assigned_packet();
};

struct J1Surf4717a0 {
    void tracked_surface_dtor();
};

extern "C" int sprintf(char *, const char *, ...);
extern "C" void *fopen(const char *, const char *) __asm__("_lom_crt_fopen");
extern "C" int fclose(void *);
extern "C" char *strncpy(char *, const char *, unsigned) __asm__("_lom_crt_strncpy");
extern "C" void *memcpy(void *, const void *, unsigned) __asm__("_lom_crt_memcpy");
extern "C" int f539660(const void *, int, int, void *);
extern "C" int f5397f0(void *, int, int, void *);

struct __attribute__((aligned(8))) J1VUnit {
    char p[0x4c];
    int f4e7150() __asm__("__ZN4G9En7f4e7150Ev");
char lom_gap_0[44]; };
struct J1ArmyObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void wr(void *fp);
    virtual void rd(void *fp);
    char p04[0x48];
    char lom_gap_0[72]; int cnt;
    char lom_gap_1[4]; char p50[0xc4 - 0x50];
    char lom_gap_2[108]; J1VUnit units[1];
};
struct J1VirtUnits {
    J1ArmyObj *obj;
    int slot[12];
    char p34[0x48 - 0x34];
    int f48, unit_count, f50, f54;
    char a58[0x2a0];
    void virtual_army_save_default();
    void f44d560();
};

extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);
extern "C" __declspec(dllimport) void __stdcall DebugBreak(void);

extern "C" int __stdcall f533888(int, int, const char *, char *, const char *, int *);
extern "C" int __stdcall f53388e(int, void *);
extern "C" int __stdcall f533894(void);
extern "C" int __stdcall f5338a0(int, int, void *, void *);
extern "C" int __stdcall f5338b2(void *, void *, void *);
extern "C" int __stdcall f5338be(int);
extern "C" int __stdcall f5338c4(int, void *, int, void *);
extern "C" void *memset(void *, int, unsigned) __asm__("_lom_crt_memset");
#pragma intrinsic(memset)
extern "C" int __stdcall f533876(int, void *);
extern "C" int __stdcall f53389a(int, void *, void *, void *, void *);
extern "C" int __stdcall f53387c(int, void *, void *, void *, int);
extern "C" __declspec(dllimport) int __stdcall GetComputerNameA(char *, unsigned long *);
extern int __stdcall f4704d0(int, int, int, int, unsigned, int, int, int);
extern "C" int __stdcall f533882(lom_iptr);
extern "C" int __stdcall f5338a6(int, char *, int);
extern "C" int __stdcall f5338ac(int *, int *, int *);
extern "C" int __stdcall f5338ca(void *);

struct J1Net3 {
    void f4b6f50(int) __asm__("__ZN1S1fEi$fa5c58ee");
    void f4b6520(int) __asm__("__lom_abi_6eb0af9200");
};

struct J1Sigs2 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    char b004[0xcc - 4];
    char lom_gap_0[12]; char cc;
    char pad1[3];
    int d0;
    int d4;
    char b8[8];
    char title[0x1d];
    char fd;
    char pad2[2];
    int f100;
    char path[0x1c];
    int f120;
    char path_rest[0x104 - 0x20];
    char b208[0x2c4 - 0x208];
    int f2c4;
    int f2c8;
    char b2cc[0x36c - 0x2cc];
    int f36c;
    char b370[0x380 - 0x370];
    int f380; int  f384; int  f388;
    char b38c[4];
    int f390; int  f394;
    char b398[0x3b4 - 0x398];
    int a3b4[5];
    int f3c8;
    int a3cc[8];
    int a3ec[8];
    int f4701f0();
    int f4701c0();
    int f4712b0();
    void f470e00();
    void f470fe0();
    void f4712e0(int, int);
    int snet_session_get_resource_a(int);
    void f471310(int, int);
    int snet_session_get_resource_b(int);
    void snet_session_log_unprocessed_message(unsigned char *m);
    int snet_session_receive_message(unsigned char *m);
    void snet_session_destroy_library();
    void f471250();
    int snet_session_join_listed_game(int);
    void f470090(int);
    int f46ff80(int);
    void f470110(char *, int, char *);
    void f46fc50(const char *);
    void snet_session_refresh_players();
    int f46fe60(int);
    int f470b20(int *, int);
    int sigs_session_receive_message(unsigned char *m);
    int f470c40(int);
    int snet_session_send_message(char *, int);
    int sigs_session_send_message(unsigned char *p, int n);
    int sigs_session_open();
};

struct J1Dbg {
    void f5047d0(const char *) __asm__("__ZN4G10N10nop_5047d0Ei");
};
struct J1SessBase {
    void f4b7930() __asm__("__ZN3G8N7f4b7930Ev");
    void f4b8b90() __asm__("__ZN3G8N7f4b8b90Ev");
    void f4b7f90() __asm__("__ZN4G8Cn7f4b7f90Ev");
    int net_local_computer_id() __asm__("__ZN3G8N21net_local_computer_idEv");
    void f4b7b90(int) __asm__("__ZN3G8N7f4b7b90Ei");
    int net_add_game_name(char *) __asm__("__ZN3G8N17net_add_game_nameEPKc");
    void f4b8b80() __asm__("__ZN3G8N7f4b8b80Ev");
    void f4b69a0(const char *, unsigned long, int) __asm__("__Z9g7_4b69a0iii");
    void net_interface_cleanup() __asm__("__ZN3G8N21net_interface_cleanupEv");
    void f4b7e20() __asm__("__ZN4G8Cq16net_pump_receiveEv");
};

struct J1Sn5047e0 {
    void f5047e0(lom_iptr, lom_iptr, int) __asm__("__ZN5G10Sn15win_message_boxEPKcS1_j");
};
struct J1VDel {
    ~J1VDel(); virtual void scalar_dtor_slot(unsigned);
};
struct J1Obj4718b0 {
    char p[0x170];
    char lom_gap_0[168]; J1VDel *f170;
    int f174;
    unsigned f178;
    void f4718b0();
    void cursor_set_visible(int);
    void cursor_redraw() __asm__("__ZN5G4CUi13cursor_redrawEv");
};

struct J1Rect {
    int l, t, r, b;
};
struct __attribute__((aligned(8))) J1Wnd471540 {
    char p0[0x20];
    char lom_gap_0[32]; int has;
    int p24;
    int x; int  y; int  w; int  h;
    J1Rect widget_get_rect();
};

struct J1Slot46cf70 {
    char p0[0x10];
    unsigned f10;
    unsigned f14;
    int f18;
    int p1c;
    int f20;
    int p24;
    int f28;
    char p2c[4];
};
struct J1Req46cf70 {
    int p0;
    int f4;
    unsigned f8;
    int fc;
};
struct J1Tab46cf70 {
    int p0;
    J1Slot46cf70 *slots;
    int container_slot_accepts_item(int idx, J1Req46cf70 *rq);
};

struct J1Ni4eb170 {
    int net_sigs_receive_tcp(char *, int, int *) __asm__("__ZN4G9Ni20net_sigs_receive_tcpEPciPi");
};

struct J1Pool492760 {
    int graphic_get_doodad(int) __asm__("__ZN8G6ImpArr18graphic_get_doodadEi");
};

struct J1ResMgr5047e0 {
    char *f505f10() __asm__("__Z19net_checksum_stringv");
};

extern "C" void __stdcall f53385e(void *, const char *, int, int);
template <int N> struct J1Sd {
    char p[N];
    ~J1Sd()
    {
        surface_memory_bytes -= 0x20;
        ((Surf *)this)->surface_free();
    }
};
struct J1BaseDt {
    int f0, f4, f8, fc;
    void *f10;
    ~J1BaseDt()
    {
        if (f10)
            f53385e(f10, str_storm_h_path_lomse, 0x3f6, 0);
        f10 = 0;
        f0 = 0;
        f4 = 0;
        f8 = 0;
        fc = 0;
    }
};
struct __attribute__((aligned(8))) J1Dt4717b0 {
#ifndef __LP64__
    char p0[0xc];
    J1BaseDt b0c;
    char p20[0x30];
    J1Sd<0x20> m50;
    J1Sd<0x84> m70;
    J1Sd<0x38> mf4;
    J1Sd<0x44> m12c;
    J1VDel *f170;
    char p174[0x28];
    J1Sd<0x38> arr[4];
#endif
    ~J1Dt4717b0();
char lom_gap_0[936]; };

struct J1Tmp14 {
    void *a;
    int b, c, d, e;
    J1Tmp14(void *o, int x, int y, int w, int h)
    {
        g_58364c += 0x14;
        a = o;
        b = x;
        c = y;
        d = w;
        e = h;
    }
    ~J1Tmp14() { g_58364c -= 0x14; }
    void doodad_clamp_rect() __asm__("__ZN5G6Pl417doodad_clamp_rectEv");
};
#ifdef __LP64__
extern "C" void lom_screen_lock(void *pl);
#endif
struct __attribute__((aligned(8))) J1Lock {
    char p[0x20];
#ifdef __LP64__
    J1Lock(int) { lom_screen_lock(this); }
#else
    J1Lock(int s) { ((Surf *)this)->f4950c0(s); }
#endif
    ~J1Lock()
    {
        surface_memory_bytes -= 0x20;
        ((Surf *)this)->surface_free();
    }
char lom_gap_0[32]; };
struct __attribute__((aligned(8))) J1Obj471490 {
    char p0[0x20];
    char lom_gap_0[32]; int f20; int  f24; int  f28; int  f2c; int  f30; int  f34;
    void f471490();
};

struct J1Net4b80f0 {
    void f4b80f0(int) __asm__("__ZN3G8N7f4b80f0Ei");
};
#pragma pack(push, 1)
struct J1SessEnt {
    int id;
    int idx;
    char name[0x19];
    int z;
};
#pragma pack(pop)

struct __attribute__((aligned(8))) J1Obj471340 {
#if 0
    long f0;
    int f4, f8;
    char p0c[0x38 - 0x10];
#else
    void *f0;
    int f4; char lom_gap_1[4]; int  f8;
    char lom_gap_2[4]; char p0c[0x14];
#endif
    char lom_gap_3[20]; int f20; int  f24; int  f28; int  f2c; int  f30; int  f34;
    void surface_allocate(int, int, int) __asm__("__ZN4G6Pl16surface_allocateEiii");
    void f495db0(void *, int, int) __asm__("__ZN5E2Pl37pl_blitEP4E2Spii");
    void f471340(J1Rect r);
};

extern char g_5831f0[];

struct J1TabD {
    int p0;
    J1Slot46cf70 *slots;
    int p8;
    int cnt;
    char p10[0x18];
    char lom_gap_0[24]; int f28; int  f2c; int  f30; int  f34; int  f38;
    int f3c; int  f40; int  f44;
    int f48;
    int container_slot_press(int idx, int a, int b);
    int container_drop_place_item(J1Req46cf70 *rq, int idx);
    int container_drop_swap_item(J1Req46cf70 *rq, int idx);
    void f46d3c0(J1Req46cf70 *rq, int idx, int add) __asm__("__ZN7G4dsCtn6execrcEPiii");
};

struct J1P4704d0 {
    Surf *s;
    int f4, f8, fc, f10;
};
struct J1Vt24 {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual J1P4704d0 *s24(int *, int);
};
struct J1Sf20 {
    Surf s;
    J1Sf20()
    {
        surface_memory_bytes += 0x20;
        s.surface_clear_fields();
    }
    ~J1Sf20()
    {
        surface_memory_bytes -= 0x20;
        s.surface_free();
    }
};
struct J1Rm474e70 {
    void pixel16_to_rgb(int *, int *, int *, unsigned short) __asm__("__ZN6G4CPix14pixel16_to_rgbEPjS0_S0_j");
};
struct J1Vq {
    char p00[0x50];
    char lom_gap_0[80]; struct J1Qv { unsigned tag; lom_iptr val; } *stk;
    int sp;
    int lim;
    char p5c[0x90 - 0x5c];
    char lom_gap_1[20]; int err;
    char lom_gap_2[4]; char p94[0xa4 - 0x94];
    char lom_gap_3[16]; int aux;
    char lom_gap_4[4]; char pa8[0xa78 - 0xa8];
    char lom_gap_5[840]; int fa78;
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void f4d05e0(unsigned, lom_svpay) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
    void f404ab0(int) __asm__("__ZN10GameScript11raise_errorEi");
};
struct J1Xe430560 {
    char p0[0x20];
    char lom_gap_0[16]; unsigned f20;
    lom_iptr f24;
    int f28;
    int f430560();
};
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" int __stdcall f5338b8(int, void *, int);
extern int g_583260;
struct J1Net7890 {
    J1SessEnt *net_computer_slot_by_id(int) __asm__("__ZN3G8N23net_computer_slot_by_idEi");
};
extern "C" void __cdecl f46ea10(void *, void *) __asm__("__Z1fPiS_");

struct __attribute__((aligned(8))) J1Ob492de0 {
    int p0; char lom_gap_0[4]; int  p4; int  f8;
};
struct J1Pool492de0 {
    J1Ob492de0 *f492de0(int) __asm__("__ZN8G6ImpArr7f492de0Ei");
};

struct J1Nd46f7c0 {
    int net_sigs_connection_status() __asm__("__ZN4G9Ni26net_sigs_connection_statusEv");
    int f4eb210(int, void *, int) __asm__("__ZN4G9Ni7f4eb210Eiii");
    int net_sigs_unload() __asm__("__ZN4G9Ni15net_sigs_unloadEv");
    void f4eacf0() __asm__("__ZN4G9Ni7f4eacf0Ev");
};
struct J1Rs46f7c0 {
    int f505f50(const char *, int);
    int f5047e0(int);
};
struct J1N5cd358 {
    void f4b6f20() __asm__("__ZN4G8Gm21time_turn_step_4b6f20Ev");
    void f4b6f50(int) __asm__("__ZN1S1fEi$fa5c58ee");
};
extern "C" __declspec(dllimport) int __stdcall J1Imp54d0c0(void);
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(void *, const char *, const char *, unsigned);

struct __attribute__((aligned(8))) J1Ni46f3f0 {
    char p[0x78];
    J1Ni46f3f0 *f4eab10();
    int f4eab70(void *, char *, char *, const char *) __asm__("__ZN4G9Ni7f4eab70EPviii");
    void net_sigs_game_close() __asm__("__ZN4G9Ni19net_sigs_game_closeEv");
    int net_sigs_unload() __asm__("__ZN4G9Ni15net_sigs_unloadEv");
    void f4eacf0() __asm__("__ZN4G9Ni7f4eacf0Ev");
    int net_sigs_connection_status() __asm__("__ZN4G9Ni26net_sigs_connection_statusEv");
    int net_sigs_my_player_number() __asm__("__ZN4G9Ni25net_sigs_my_player_numberEv");
    int net_sigs_player_count() __asm__("__ZN4G9Ni21net_sigs_player_countEv");
    int f4eb280() __asm__("__ZN4G9Ni7f4eb280Ev");
    int net_sigs_player_name(char *, int, int) __asm__("__ZN4G9Ni20net_sigs_player_nameEPcji");
char lom_gap_0[96]; };
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameA(void *, char *, unsigned long);
extern "C" __declspec(dllimport) int __stdcall J1Imp54d098(char *);
extern "C" void *__stdcall f533864(int, const char *, int, int);
extern "C" __declspec(dllimport) int __stdcall J1Imp54d29c(int);
extern "C" void _splitpath(const char *, char *, char *, char *, char *);
extern "C" int sprintf(char *, const char *, ...);
extern "C" char *strncpy(char *, const char *, unsigned);
extern "C" char *strcpy(char *, const char *);
#pragma intrinsic(strcpy)
