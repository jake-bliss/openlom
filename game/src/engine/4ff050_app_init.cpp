#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/file_windows.h"
#include "../../include/lom/lp64.h"
#pragma intrinsic(strlen, strcpy)
extern "C" __declspec(dllimport) int __stdcall CreateDirectoryA(const char *, void *);
extern "C" __declspec(dllimport) int __stdcall h54d35c(int);
#include "../../include/lom/direct.h"
extern char str_start_gs[], g_5572e4[], str_sndfx_mpq[], str_imp_mpq[], str_pic_mpq[], str_gs_mpq[], str_special_mpq[];
extern char g_560f20[], g_55ea60[];
extern int g_584c14, gs_checksum_enabled, script_checksum;
struct __attribute__((aligned(8))) E3Px {
    char p[0x8c];
    char lom_gap_0[104]; int m8c;
    char p90[0xaa0 - 0x90];
    E3Px(const char *, const char *) __asm__("__lom_thisret___ZN4G9Sx7f4d2160Ell");
    void f4d5c70(int) __asm__("__lom_abi_9fcc278615");
    void script_run_file(const char *) __asm__("__ZN4G9Lx15script_run_fileEPKc");
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
char lom_gap_1[864]; };
struct E3Rt { int l, t, r, b; void set(int a, int b2, int c, int d) { l = a; t = b2; r = c; b = d; } };
struct E3Bf {
    int a; int  n; int  c; int  d;
    char *p;
    E3Rt rc;
    void init(int bytes, int cnt, int ww, int hh, int tt)
    {
        if (p != 0) eng_dbg_free(p, eng_dbg_file, 0x3f6, 0);
        p = 0; a = 0; n = 0; c = 0; d = 0; rc.set(0, tt, ww, hh);
        p = (char *)eng_dbg_alloc(bytes, eng_dbg_file, 0x3fa, 0);
        if (p != 0) n = cnt;
    }
};
struct E3Sl {
    char p[0x2e8];
    int m2e8;
    char p2ec[0x400 - 0x2ec];
    void f52c720(int) __asm__("__ZN4G12Z7f52c720Ei");
};
struct E3S1 { void ring_queue_init(int, int) __asm__("__ZN4G8Bm15ring_queue_initEii"); };
struct E3S2 { void unit_type_table_alloc(int) __asm__("__ZN7G12Pool21unit_type_table_allocEi"); };
struct E3S3 { void f50d030(int) __asm__("__ZN6Pool3024tsprite_type_table_allocEi"); };
struct E3S4 { void f51bc30() __asm__("__Z7op_noopP10GameScript"); };
struct E3S5 { void f4c98c0() __asm__("__Z7f4c98c0v"); };
struct E3S6 { int sound_manager_init_directsound() __asm__("__ZN6G4CSnd30sound_manager_init_directsoundEv"); };
struct E3Vo { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual int v17(int) __asm__("__ZN4G8Tn7f4bd210EPv"); };
struct E3Wi {
    char p0[8];
    char lom_gap_0[8]; int m8;
    char name[0x104];
    char lom_gap_1[40]; int m110;
    char lom_gap_2[4]; int m114; int  m118; int  m11c; int  m120; int  m124; char lom_gap_3[4]; int  m128; char lom_gap_4[4]; int  m12c;
    char p130[0x1c0 - 0x130];
    char lom_gap_5[132]; E3S4 m1c0;
    char p1c1[0x268 - 0x1c1];
    char lom_gap_6[20]; int m268; int  m26c;
    char lom_gap_7[4]; char p270[8];
    E3S5 m278;
    char p279[0x68c - 0x279];
    char lom_gap_8[20]; int m68c;
    char lom_gap_9[4]; char p690[0x6b0 - 0x690];
    char lom_gap_10[8]; int m6b0; int  m6b4;
    char p6b8[0x6d0 - 0x6b8];
    int m6d0; char lom_gap_11[4]; int  m6d4;
    char p6d8[0x920 - 0x6d8];
    char lom_gap_12[4]; E3S6 m920;
    char p921[0x2be8 - 0x921];
    char lom_gap_13[504]; E3Vo m2be8;
    char p2bec[0x22f08 - 0x2bec];
    char lom_gap_14[68]; E3Bf bA; E3Bf  bB; E3Bf  bC; E3Bf  bD;
    char p22f98[0x22fbc - 0x22f98];
    E3Bf bE;
    char p22fe0[0x23090 - 0x22fe0];
    char lom_gap_15[40]; E3Px *m23090;
    char p23094[0x232a4 - 0x23094];
    char lom_gap_16[528]; int m232a4;
    E3Sl sl[8];
    char pe[0x487dc - 0x232a8 - 0x2000];
    char lom_gap_17[25720]; E3S1 m487dc;
    char p487dd[0x48804 - 0x487dd];
    char lom_gap_18[32]; E3S2 m48804;
    char p48805[0x4881c - 0x48805];
    char lom_gap_19[8]; E3S3 m4881c;
    int app_init(int a1, int a2, int a3, lom_iptr a4);
    void f504f60() __asm__("__ZN5G10Fq11init_504f60Ev");
    void f4feac0(int) __asm__("__ZN5G10Va13valloc_4feac0Ej");
    int f4fec10() __asm__("__Z22reg_read_special_valuev");
    void f4fec80() __asm__("__ZN4D1Cp6cdpathEv");
    void f4fee00(lom_iptr) __asm__("__ZN4D5Cl22app_parse_command_lineEPc");
    void f4fed50() __asm__("__ZN5D1Cd28cd_checkEv");
    void f4feb10(const char *, int *) __asm__("__ZN5E3Dir23file_open_in_dir_4feb10EPKcl");
    int display_init_directdraw() __asm__("__ZN6G4CGfx23display_init_directdrawEv");
    int f49aa80() __asm__("__ZN4G6Gm7f49aa80Ev");
};
int E3Wi::app_init(int a1, int a2, int a3, lom_iptr a4)
{
    int i;
    int r;
    m23090 = new E3Px(g_560f20, g_55ea60);
    if (m23090 == 0) r = 0;
    else {
    m487dc.ring_queue_init(1000, 0x105);
    m48804.unit_type_table_alloc(500);
    m4881c.f50d030(0x32);
    m232a4 = 0;
    for (i = 0; i < 8; i++) {
        sl[i].m2e8 = 2;
        sl[i].f52c720(i);
    }
    i = 0;
    sl[m232a4].m2e8 = 0;
    bA.init(16000, 1000, 0x27f, 0x1df, i);
    bE.init(800, 0x32, 0x27f, 0x1df, i);
    bC.init(800, 0x32, 0x27f, 0x17f, i);
    bB.init(16000, 1000, 0x27f, 0x17f, i);
    bD.init(16000, 1000, 0x27f, 0x17f, i);
    f504f60();
    m6d4 = 0x30;
    lom_cst(8, &(m6d0),  (0));
    lom_cst(8, &(m26c),  (a3));
    m268 = a2;
    lom_cst(8, &(m128),  (0));
    if (g_584c14 != 0) {
        f4feac0(5000000);
        m8 = f4fec10();
    }
    strcpy(name, str_start_gs);
    lom_cst(8, &(m110),  (0));
    f4fec80();
    f4fee00(a4);
    f4fed50();
    CreateDirectoryA(g_5572e4, 0);
    if (m12c != 0) {
        if (m8 == 0) {
            f4feb10(str_sndfx_mpq, &m120);
            f4feb10(str_imp_mpq, &m124);
            f4feb10(str_pic_mpq, &m118);
            f4feb10(str_gs_mpq, &m11c);
        } else {
            f4feb10(str_special_mpq, &m114);
            f4feb10(str_imp_mpq, &m124);
            f4feb10(str_pic_mpq, &m118);
            f4feb10(str_gs_mpq, &m11c);
            f4feb10(str_sndfx_mpq, &m120);
        }
    }
    int t1 = display_init_directdraw();
    r = 0;
    if (t1) {
        int t2 = m2be8.v17(m68c);
        r = 0;
        if (t2) {
            int t3 = f49aa80();
            r = 0;
            if (t3) {
                if (m920.sound_manager_init_directsound()) h54d35c(0);
                m1c0.f51bc30();
                g_state.path_worker_start_thread();
                m278.f4c98c0();
                m23090->f4d5c70(m6b0);
                m23090->m8c = m6b4;
                script_checksum = 0;
                gs_checksum_enabled = 1;
                m23090->script_run_file(name);
                gs_checksum_enabled = 0;
                r = 1;
            }
        }
    }
    }
    return r;
}
