#include "../../include/lom/unit.h"
#include "../../include/lom/types/sound_manager.h"
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);
#include "../../include/lom/direct.h"
#ifdef __LP64__
extern "C" int sprintf(char *, const char *, ...);
extern "C" void lom_bypass_log(const char *);
extern "C" int lom_clicks_fired(void);
#ifdef __LP64__
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
#endif
extern char g_584ae8[], g_584ca8[], g_584d60[], g_585b88[], g_585b8c[], g_5876d0[], g_5cd358[], network_session[];
extern SoundManager g_585408;
#include "../../include/lom/lp64.h"
extern "C" int f53a110();
extern "C" int f48c150() __asm__("__Z17net_frame_advancev");
extern int g_5834f4, g_5834e8, g_5834f0, g_5834ec, g_5834dc, g_583578, g_5834e0, g_5834e4;
extern int app_quit_flag, local_player_record_index, g_5a7adc, g_585b90, g_5876d4, g_586780, ambient_volume_setting, g_586788;
extern int g_5a8078[];
extern char ui_edge_scroll_dir;
extern long game_script_vm;
extern char g_5a7a14[];
struct E2Vt {
    int pad[4];
};
struct E2Ob {
    int f4c9810() __asm__("__ZN5G9Dlg7f4c9810Ev");
    void f51a930() __asm__("__ZN7E4GBase2v9Ev");
    void net_tick_flush_pending() __asm__("__ZN4G7Rs22net_tick_flush_pendingEv");
    int f4c5ca0(int a, int b) __asm__("__ZN4G9Tm7f4c5ca0Eii");
    void tick_alarm_list_run(long a, int b, int c) __asm__("__ZN8G1BListA19tick_alarm_list_runEPvjj");
    void f4a6850() __asm__("__ZN5G7ZSl7f4a6850Ev");
    void f51ac00(void *p) __asm__("__ZN7E4GBase2v3El");
    void sprite_zorder_draw_all(int a) __asm__("__ZN5G7ZSl22sprite_zorder_draw_allEi");
    void f5007e0(int a) __asm__("__ZN4E3Wd14win_redraw_allEi");
    void f476c20() __asm__("__ZN5D1Gfx19display_flush_dirtyEv");
    int f4f66a0(int t) __asm__("__ZN7T4f66a019shared_vslot_4f66a0Ei");
    int f4f6270() __asm__("__ZN11EntityTable14build_sorted_aEv");
    void f4f62f0() __asm__("__ZN11EntityTable14build_sorted_bEv");
    void lightning_tick() __asm__("__ZN4G7Sl14lightning_tickEv");
    void sound_ambient_tick(int a) __asm__("__ZN9G4CSndObj18sound_ambient_tickEi");
};
struct E2Dv {
    virtual int __stdcall v0() = 0;
    virtual int __stdcall v1() = 0;
    virtual int __stdcall v2() = 0;
    virtual int __stdcall v3() = 0;
    virtual int __stdcall v4() = 0;
    virtual int __stdcall v5() = 0;
    virtual int __stdcall v6(int *p) = 0;
    virtual int __stdcall v7(int *p) = 0;
    virtual int __stdcall v8() = 0;
    virtual int __stdcall v9(char *p) = 0;
    virtual int __stdcall v10() = 0;
    virtual int __stdcall v11() = 0;
    virtual int __stdcall v12() = 0;
    virtual int __stdcall v13() = 0;
    virtual int __stdcall v14() = 0;
    virtual int __stdcall v15(int v) = 0;
    virtual int __stdcall v16(int v) = 0;
};
struct __attribute__((aligned(8))) E2Tk {
    char p0[0x482c];
    char lom_gap_0[11140]; char o482c;
    char p1[0x4848 - 0x482d];
    char lom_gap_1[12]; char o4848;
    char p2[0x4d4c - 0x4849];
    char lom_gap_2[372]; char o4d4c;
    char p3[0x4dc8 - 0x4d4d];
    char lom_gap_3[72]; int a4dc8;
    int a4dcc;
    char lom_gap_4[4]; char p4[0x4dd8 - 0x4dd0];
    char lom_gap_5[8]; char o4dd8;
    char p5[0x4fac - 0x4dd9];
    char lom_gap_6[36]; int a4fac;
    int a4fb0;
    char p6[0x5008 - 0x4fb4];
    char lom_gap_7[12]; int a5008;
    char p7[0x5024 - 0x500c];
    char lom_gap_8[4]; int a5024;
    char p8[0x228ac - 0x5028];
    char lom_gap_9[13260]; int a228ac;
    int a228b0;
    int f482180() __asm__("__ZN6G5Gs1024time_players_idle_482180Ev");
    void f4819c0(int v) __asm__("__lom_abi_bb85e796d9");
    int f484e10() __asm__("__ZN5G5GsZ14game_pause_getEv");
    void f460eb0(int v) __asm__("__ZN5G3HPl25player_mask_update_460eb0Ei");
    void f40afc0() __asm__("__ZN4G1BT27army_flush_pending_commandsEv");
    void f461a00() __asm__("__ZN4G3VG11combat_tickEv");
    void f481a30(int t) __asm__("__ZN6G5Gs8321end_turn_slots_481a30Ei");
    int f481f80() __asm__("__ZN5G5Gs918net_can_act_481f80Ev");
    void f482020() __asm__("__ZN10E2Gs48202028turn_timer_update_and_bannerEv");
    void f48a0e0() __asm__("__ZN6G5GsAV16net_watch_48a0e0Ev");
    void f417930() __asm__("__ZN2G714army_tu_417930Ev");
    void f504810() __asm__("__ZN4E4Bs14buttons_504810Ev");
    unsigned main_tick();
};
#define OBJ(t, a) ((t *)(a))
#define VCALL(p, off) (*(int (__stdcall **)())LOM_VTP(p, off))
unsigned E2Tk::main_tick()
{
    unsigned t0 = GetTickCount();
    {
        static int dn;
        if (lom_clicks_fired() && dn < 12 && (dn++ % 3) == 0) {
            char dbg[200];
            sprintf(dbg, "TICK t0=%u b0=%d ac=%d a7adc=%d", t0, a228b0, a228ac, (int)g_5a7adc);
            lom_bypass_log(dbg);
        }
    }
    if ((int)(t0 - a228b0) < a228ac) {
        if (OBJ(E2Ob, g_584d60)->f4c9810() == 0 && ui_edge_scroll_dir > -1) {
            OBJ(E2Ob, g_5876d0)->f51a930();
            return 0;
        }
        return 0;
    }
    lom_cst(8, &(a228b0),  (a228ac + a228b0));
    g_5834f4 = g_5834f4 + 1;
    if (g_5834f4 > 0x32) {
        g_5834f4 = 0;
        a4fac = a4fb0;
        a4fb0 = ((E2Ob *)&o4dd8)->f4c5ca0(0x140, 0xc0);
    }
    if (g_5834e8 != 0)
        g_5834f0 = g_5834f0 + 1;
    int local_8 = 0;
    if ((unsigned)a228b0 < t0) {
        int n = (int)(t0 - a228b0) / a228ac;
        local_8 = n;
        if (f482180() != 0) {
            if (n != 0) {
                if (g_5834e8 == 0) {
                    g_5834e8 = 1;
                    g_5834f0 = 0;
                    g_5834ec = t0;
                } else if (g_5834f0 > 10) {
                    g_5834e8 = 0;
                    int q = (t0 - g_5834ec) / (unsigned)g_5834f0 + 2;
                    if (q >= a228ac && q <= 0x1f4)
                        f4819c0(q);
                }
            } else {
                g_5834e8 = 0;
            }
        } else {
            int k;
            E2Vt *nv = *(E2Vt **)network_session;
            if (nv == 0 || (k = *(int *)((char *)nv + (272))) < 1)
                k = 1;
            if (k < 2)
                lom_cst(8, &(a228b0),  (t0));
        }
    }
    g_5834dc = t0;
    OBJ(E2Ob, g_5cd358)->net_tick_flush_pending();
    if (app_quit_flag != 0)
        return 0;
    unsigned t1 = GetTickCount();
    g_583578 = 0;
    int ok = f484e10() != 0;
    if (!ok) {
        if (a5024 > 0) {
            f460eb0(a5024 - 1);
            ok = 1;
        } else {
            g_583578 = f48c150();
            if (g_583578 == 0)
                return 0;
            f40afc0();
        }
    }
    if (!ok) {
        if (g_5a8078[local_player_record_index * 256] == 3)
            f461a00();
        int c = a5008 + 1;
        a5008 = c;
        ((E2Ob *)&o4d4c)->tick_alarm_list_run(game_script_vm, c, 0);
        GetTickCount();
        f481a30(t1);
        if (OBJ(E2Ob, g_584d60)->f4c9810() == 0 && ui_edge_scroll_dir == -1)
            ((E2Ob *)&o482c)->f4a6850();
#ifdef __LP64__
        lom_dbg_tn("mvc", a4dc8, 0, 0, 0);
#endif
        a4dcc = a4dc8;
        a4dc8 = 0;
        int r = ((E2Ob *)&o4848)->f4f66a0(t1);
        if (r != 0 && ((E2Ob *)&o4848)->f4f6270() == 0)
            ((E2Ob *)&o4848)->f4f62f0();
        if (f481f80() != 0)
            f482020();
        f48a0e0();
        if (local_8 > 0 && (a5008 & 1) != 0 && f482180() != 0) {
            g_5834e0 = g_5834e0 + 1;
            OBJ(E2Ob, g_584ca8)->lightning_tick();
            return r;
        }
        g_5834e4 = g_5834e4 + 1;
        if (OBJ(E2Ob, g_584d60)->f4c9810() == 0) {
            if (ui_edge_scroll_dir > -1) {
                OBJ(E2Ob, g_5876d0)->f51a930();
            } else if (g_5a7adc != 0) {
                OBJ(E2Ob, g_5876d0)->f51ac00(g_5a7a14);
                ((E2Ob *)&o482c)->sprite_zorder_draw_all(0);
                if (g_5a8078[local_player_record_index * 256] == 8)
                    f504810();
                OBJ(E2Ob, g_584ae8)->f5007e0(0);
                OBJ(E2Ob, g_584ae8)->f476c20();
            }
        }
        OBJ(E2Ob, g_584ca8)->lightning_tick();
        E2Dv *d = *(E2Dv **)g_585b8c;
        if (d != 0 && g_5a8078[local_player_record_index * 256] == 2) {
            char loc4[4];
            d->v9(loc4);
            if ((loc4[0] & 5) != 0) {
                d = *(E2Dv **)g_585b8c;
                d->v7(&local_8);
                local_8 = local_8 + g_586788 * 1000;
                d = *(E2Dv **)g_585b8c;
                d->v16(local_8);
            }
        }
        E2Dv *e = *(E2Dv **)g_585b88;
        if (g_5876d4 != -1 && e != 0) {
            e->v6(&g_586780);
            g_586780 = g_586780 - 200;
            e = *(E2Dv **)g_585b88;
            ((E2Dv *)*(E2Dv **)g_585b88)->v15(g_586780);
        }
        e = *(E2Dv **)g_585b88;
        if (g_5876d4 == -1 && e != 0) {
            e->v6(&g_586780);
            int cur = g_586780;
            if (cur < ambient_volume_setting) {
                cur = cur + 200;
                g_586780 = cur;
                if (cur > ambient_volume_setting) {
                    cur = ambient_volume_setting;
                    g_586780 = cur;
                }
                E2Dv *e2 = *(E2Dv **)g_585b88;
                e2->v15(cur);
            }
        }
        int rr = f53a110();
        if (((rr * 100) + (((rr * 100) >> 31) & 0x7fff)) >> 15 == 0x2a)
            g_585408.sound_ambient_tick(g_585b90);
        if (g_5a8078[local_player_record_index * 256] != 3)
            f417930();
        return r;
    }
    if (OBJ(E2Ob, g_584d60)->f4c9810() == 0 && ui_edge_scroll_dir > -1) {
        OBJ(E2Ob, g_5876d0)->f51a930();
        return 0;
    }
    if (g_5a7adc != 0) {
        ((E2Ob *)&o482c)->f4a6850();
        OBJ(E2Ob, g_5876d0)->f51ac00(g_5a7a14);
        ((E2Ob *)&o482c)->sprite_zorder_draw_all(0);
        OBJ(E2Ob, g_584ae8)->f5007e0(0);
        OBJ(E2Ob, g_584ae8)->f476c20();
    }
    return 0;
}
#else
extern char g_584ae8[], g_584ca8[], g_584d60[], g_585b88[], g_585b8c[], g_5876d0[], g_5cd358[], network_session[];
extern SoundManager g_585408;
extern "C" int f53a110();
extern "C" int f48c150();
extern int g_5834f4, g_5834e8, g_5834f0, g_5834ec, g_5834dc, g_583578, g_5834e0, g_5834e4;
extern int app_quit_flag, local_player_record_index, g_5a7adc, g_585b90, g_5876d4, g_586780, ambient_volume_setting, g_586788;
extern int g_5a8078[];
extern char ui_edge_scroll_dir;
extern long game_script_vm;
extern char g_5a7a14[];
struct E2Vt {
    int pad[4];
};
struct E2Ob {
    int f4c9810();
    void f51a930();
    void net_tick_flush_pending();
    int f4c5ca0(int a, int b);
    void tick_alarm_list_run(long a, int b, int c);
    void f4a6850();
    void f51ac00(void *p);
    void sprite_zorder_draw_all(int a);
    void f5007e0(int a);
    void f476c20();
    int f4f66a0(int t);
    int f4f6270();
    void f4f62f0();
    void lightning_tick();
    void sound_ambient_tick(int a);
};
struct E2Dv {
    virtual int __stdcall v0() = 0;
    virtual int __stdcall v1() = 0;
    virtual int __stdcall v2() = 0;
    virtual int __stdcall v3() = 0;
    virtual int __stdcall v4() = 0;
    virtual int __stdcall v5() = 0;
    virtual int __stdcall v6(int *p) = 0;
    virtual int __stdcall v7(int *p) = 0;
    virtual int __stdcall v8() = 0;
    virtual int __stdcall v9(char *p) = 0;
    virtual int __stdcall v10() = 0;
    virtual int __stdcall v11() = 0;
    virtual int __stdcall v12() = 0;
    virtual int __stdcall v13() = 0;
    virtual int __stdcall v14() = 0;
    virtual int __stdcall v15(int v) = 0;
    virtual int __stdcall v16(int v) = 0;
};
struct E2Tk {
    char p0[0x482c];
    char o482c;
    char p1[0x4848 - 0x482d];
    char o4848;
    char p2[0x4d4c - 0x4849];
    char o4d4c;
    char p3[0x4dc8 - 0x4d4d];
    int a4dc8;
    int a4dcc;
    char p4[0x4dd8 - 0x4dd0];
    char o4dd8;
    char p5[0x4fac - 0x4dd9];
    int a4fac;
    int a4fb0;
    char p6[0x5008 - 0x4fb4];
    int a5008;
    char p7[0x5024 - 0x500c];
    int a5024;
    char p8[0x228ac - 0x5028];
    int a228ac;
    int a228b0;
    int f482180();
    void f4819c0(int v);
    int f484e10();
    void f460eb0(int v);
    void f40afc0();
    void f461a00();
    void f481a30(int t);
    int f481f80();
    void f482020();
    void f48a0e0();
    void f417930();
    void f504810();
    unsigned main_tick();
};
#define OBJ(t, a) ((t *)(a))
#define VCALL(p, off) (*(int (__stdcall **)())((*(int **)(p)) + (off) / 4))
unsigned E2Tk::main_tick()
{
    unsigned t0 = GetTickCount();
    if ((int)(t0 - a228b0) < a228ac) {
        if (OBJ(E2Ob, g_584d60)->f4c9810() == 0 && ui_edge_scroll_dir > -1) {
            OBJ(E2Ob, g_5876d0)->f51a930();
            return 0;
        }
        return 0;
    }
    a228b0 = a228ac + a228b0;
    g_5834f4 = g_5834f4 + 1;
    if (g_5834f4 > 0x32) {
        g_5834f4 = 0;
        a4fac = a4fb0;
        a4fb0 = ((E2Ob *)&o4dd8)->f4c5ca0(0x140, 0xc0);
    }
    if (g_5834e8 != 0)
        g_5834f0 = g_5834f0 + 1;
    int local_8 = 0;
    if ((unsigned)a228b0 < t0) {
        int n = (int)(t0 - a228b0) / a228ac;
        local_8 = n;
        if (f482180() != 0) {
            if (n != 0) {
                if (g_5834e8 == 0) {
                    g_5834e8 = 1;
                    g_5834f0 = 0;
                    g_5834ec = t0;
                } else if (g_5834f0 > 10) {
                    g_5834e8 = 0;
                    int q = (t0 - g_5834ec) / (unsigned)g_5834f0 + 2;
                    if (q >= a228ac && q <= 0x1f4)
                        f4819c0(q);
                }
            } else {
                g_5834e8 = 0;
            }
        } else {
            int k;
            E2Vt *nv = *(E2Vt **)network_session;
            if (nv == 0 || (k = *(int *)((char *)nv + 0x100)) < 1)
                k = 1;
            if (k < 2)
                a228b0 = t0;
        }
    }
    g_5834dc = t0;
    OBJ(E2Ob, g_5cd358)->net_tick_flush_pending();
    if (app_quit_flag != 0)
        return 0;
    unsigned t1 = GetTickCount();
    g_583578 = 0;
    int ok = f484e10() != 0;
    if (!ok) {
        if (a5024 > 0) {
            f460eb0(a5024 - 1);
            ok = 1;
        } else {
            g_583578 = f48c150();
            if (g_583578 == 0)
                return 0;
            f40afc0();
        }
    }
    if (!ok) {
        if (g_5a8078[local_player_record_index * 256] == 3)
            f461a00();
        int c = a5008 + 1;
        a5008 = c;
        ((E2Ob *)&o4d4c)->tick_alarm_list_run(game_script_vm, c, 0);
        GetTickCount();
        f481a30(t1);
        if (OBJ(E2Ob, g_584d60)->f4c9810() == 0 && ui_edge_scroll_dir == -1)
            ((E2Ob *)&o482c)->f4a6850();
        a4dcc = a4dc8;
        a4dc8 = 0;
        int r = ((E2Ob *)&o4848)->f4f66a0(t1);
        if (r != 0 && ((E2Ob *)&o4848)->f4f6270() == 0)
            ((E2Ob *)&o4848)->f4f62f0();
        if (f481f80() != 0)
            f482020();
        f48a0e0();
        if (local_8 > 0 && (a5008 & 1) != 0 && f482180() != 0) {
            g_5834e0 = g_5834e0 + 1;
            OBJ(E2Ob, g_584ca8)->lightning_tick();
            return r;
        }
        g_5834e4 = g_5834e4 + 1;
        if (OBJ(E2Ob, g_584d60)->f4c9810() == 0) {
            if (ui_edge_scroll_dir > -1) {
                OBJ(E2Ob, g_5876d0)->f51a930();
            } else if (g_5a7adc != 0) {
                OBJ(E2Ob, g_5876d0)->f51ac00(g_5a7a14);
                ((E2Ob *)&o482c)->sprite_zorder_draw_all(0);
                if (g_5a8078[local_player_record_index * 256] == 8)
                    f504810();
                OBJ(E2Ob, g_584ae8)->f5007e0(0);
                OBJ(E2Ob, g_584ae8)->f476c20();
            }
        }
        OBJ(E2Ob, g_584ca8)->lightning_tick();
        E2Dv *d = *(E2Dv **)g_585b8c;
        if (d != 0 && g_5a8078[local_player_record_index * 256] == 2) {
            char loc4[4];
            d->v9(loc4);
            if ((loc4[0] & 5) != 0) {
                d = *(E2Dv **)g_585b8c;
                d->v7(&local_8);
                local_8 = local_8 + g_586788 * 1000;
                d = *(E2Dv **)g_585b8c;
                d->v16(local_8);
            }
        }
        E2Dv *e = *(E2Dv **)g_585b88;
        if (g_5876d4 != -1 && e != 0) {
            e->v6(&g_586780);
            g_586780 = g_586780 - 200;
            e = *(E2Dv **)g_585b88;
            ((E2Dv *)*(E2Dv **)g_585b88)->v15(g_586780);
        }
        e = *(E2Dv **)g_585b88;
        if (g_5876d4 == -1 && e != 0) {
            e->v6(&g_586780);
            int cur = g_586780;
            if (cur < ambient_volume_setting) {
                cur = cur + 200;
                g_586780 = cur;
                if (cur > ambient_volume_setting) {
                    cur = ambient_volume_setting;
                    g_586780 = cur;
                }
                E2Dv *e2 = *(E2Dv **)g_585b88;
                e2->v15(cur);
            }
        }
        int rr = f53a110();
        if (((rr * 100) + (((rr * 100) >> 31) & 0x7fff)) >> 15 == 0x2a)
            g_585408.sound_ambient_tick(g_585b90);
        if (g_5a8078[local_player_record_index * 256] != 3)
            f417930();
        return r;
    }
    if (OBJ(E2Ob, g_584d60)->f4c9810() == 0 && ui_edge_scroll_dir > -1) {
        OBJ(E2Ob, g_5876d0)->f51a930();
        return 0;
    }
    if (g_5a7adc != 0) {
        ((E2Ob *)&o482c)->f4a6850();
        OBJ(E2Ob, g_5876d0)->f51ac00(g_5a7a14);
        ((E2Ob *)&o482c)->sprite_zorder_draw_all(0);
        OBJ(E2Ob, g_584ae8)->f5007e0(0);
        OBJ(E2Ob, g_584ae8)->f476c20();
    }
    return 0;
}
#endif
