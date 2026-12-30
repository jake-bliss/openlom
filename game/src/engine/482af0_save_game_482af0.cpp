#define LOM_BIND_19 __asm__("__ZN6G5ProgC2Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap6346.h"

#include "../../include/lom/game/files/save_load.h"
extern char g_5cd2ec[];
extern "C" void *f539610(const char *path, const char *mode);
extern "C" char *__cdecl strcpy(char *, const char *);
#pragma intrinsic(strcpy)
extern "C" int f539660(const void *, int, int, void *);
extern "C" int f53ac20(void *fp);
extern char str_mode_wb[];
extern char g_55b190[], save_version[], g_55b1a8[], g_55b168[], g_55b170[], g_55b178[], g_55b180[], g_55b188[], g_55b198[], g_55b1a0[];
struct __attribute__((aligned(8))) E2PrL : E2Prog {
    ~E2PrL() __asm__("__lom_thisret___ZN7G5Prog217prog_close_4875f0Ev");
char lom_gap_0[4]; };
struct E2Q524 { int f524340(int a, int b) __asm__("__ZN7G12Pool7f524340Eii"); };
struct __attribute__((aligned(8))) E2Sv {
    char p00[0x8c];
    char lom_gap_0[100]; int st;
    char lom_gap_1[4]; char p90[0x14];
    char lom_gap_2[20]; int cprog;
    char pa8[0x54d - 0xa8];
    char lom_gap_3[680]; char b54d; char  b54e; char  b54f;
    int f4839a0(void *fp, void *a, void *b) __asm__("__lom_abi_4c2d962dc9");
    int map_write_cells(void *fp) __asm__("__ZN5G7Map15map_write_cellsEPi");
    int map_write_loc_flags(void *fp) __asm__("__ZN5G7Map19map_write_loc_flagsEPi");
    int scenario_flags_write(void *fp) __asm__("__ZN4G9Fl20scenario_flags_writeEPv");
    int f4f6bc0(void *fp) __asm__("__ZN11EntityTable4saveEPv");
    int sel_save_to_file(void *fp) __asm__("__ZN5G12Z716sel_save_to_fileEPv");
    int polymorph_table_save(void *fp) __asm__("__ZN5G12LC20polymorph_table_saveEPv");
    int quest_list_write(void *fp) __asm__("__ZN4G8Ar16quest_list_writeEPv");
    int f4bce20(void *fp) __asm__("__ZN5E2Sw57tn_saveEPi");
    int region_map_write(void *fp) __asm__("__ZN4G9Tm16region_map_writeEPv");
    int tick_alarm_list_save(void *fp) __asm__("__ZN8G1BListA20tick_alarm_list_saveEPi");
    int turn_alarm_list_save(void *fp) __asm__("__ZN8G1BListB20turn_alarm_list_saveEPi");
    int event_alarm_list_save(void *fp) __asm__("__ZN8G1BListC21event_alarm_list_saveEPi");
    int move_alarm_list_save(void *fp) __asm__("__ZN8G1CListA20move_alarm_list_saveEPi");
    int discover_alarm_list_save(void *fp) __asm__("__ZN8G1CListB24discover_alarm_list_saveEPi");
    int champion_brain_list_save(void *fp) __asm__("__ZN8G1CListC24champion_brain_list_saveEPi");
    int save_game(const char *path);
};
struct E2SvRec {
    int f;
    char name[0x20];
};
#define SV(t, o) (*(t *)((char *)this + (o)))
#define SVP(i, o) (*(int *)((char *)this + (i) * 0x1d84 + (o)))
#ifdef __LP64__
#include "lom_enhanced.h"
extern "C" void SDL_Log(const char *, ...);
extern "C" int lom_path_rename(const char *from, const char *to);
extern "C" int lom_path_remove(const char *path);
extern "C" void *lom_save_open(const char *path, const char *mode);
extern "C" int lom_save_close(void *);
extern "C" void lom_save_drop(void *);
static int lom_autosave_due, lom_save_quiet;
#endif
int E2Sv::save_game(const char *path)
{
#ifdef __LP64__
    void *fp = lom_save_open(path, str_mode_wb);
#else
    void *fp = f539610(path, str_mode_wb);
#endif
    if (fp == 0)
        return 0;
    if (st != 7)
        st = 6;
    E2PrL pr;
#ifdef __LP64__
    if (!lom_save_quiet)
#endif
    pr.f487610(cprog);
    f539660(g_55b190, 8, 1, fp);
    f539660(save_version, 4, 1, fp);
    pr.f487650(f53ac20(fp));
    f539660(g_55b1a8, 8, 1, fp);
    char c = b54f;
    b54d = 1;
    if (c > 1)
        c = 1;
    b54d = c;
    char d = b54e;
    if (c <= d)
        c = d;
    b54d = c;
    E2SvRec recs[16];
    int i;
    for (i = 0; i < 16; i++) {
        strcpy(recs[i].name, (char *)this + ((lom_ix(i * 0x1d84) - 0) / 7556 * 8384 + 0) + (32384));
        recs[i].f = (*(int *)((char *)this + ((lom_ix((i) * 0x1d84) - 0) / 7556 * 8384 + 0) + (38144)));
    }
    f4839a0(fp, (char *)this + (2116), recs);
    f539660(g_55b168, 8, 1, fp);
    SV(E2Sv, 29616).map_write_cells(fp);
    SV(E2Sv, 29616).map_write_loc_flags(fp);
    SV(E2Sv, 30760).scenario_flags_write(fp);
    f539660(g_55b170, 8, 1, fp);
    SV(E2Sv, 29656).f4f6bc0(fp);
    f539660(g_55b178, 8, 1, fp);
    ((E2Sv *)&g_584ae8)->sel_save_to_file(fp);
    pr.f487650(f53ac20(fp));
    f539660(g_55b180, 8, 1, fp);
    f539660((char *)this + (32140), 4, 1, fp);
    f539660((char *)this + (32144), 4, 1, fp);
    f539660((char *)this + (166400), 4, 1, fp);
    if (SV(E2Sv, 168824).polymorph_table_save(fp) != 0 &&
        f539660((char *)this + (32048), 4, 1, fp) == 1 &&
        f539660((char *)this + (32080), 4, 1, fp) == 1 &&
        f539660((char *)this + (32084), 0x20, 1, fp) == 1 &&
        (f539660((char *)this + ( 31504 ), 4, 1, fp), SV(E2Sv, 31472).quest_list_write(fp) != 0) &&
        f539660((char *)this + (168944), 0xc8, 1, fp) == 1 &&
        f539660((char *)this + (169144), 4, 1, fp) == 1) {
    } else {
#ifdef __LP64__
        lom_save_drop(fp);
#else
        f5394d0(fp);
#endif
        return 0;
    }
    pr.f487650(f53ac20(fp));
    f539660(g_55b188, 8, 1, fp);
    for (i = 0; i < 16; i++) {
        pr.f487650(f53ac20(fp));
        int fl = (*(int *)((char *)this + ((lom_ix((i) * 0x1d84) - 0) / 7556 * 8384 + 0) + (38176)));
        if ((fl & 1) != 0 || (fl & 0x80) == 0x80) {
            f539660(&i, 4, 1, fp);
            SV(E2Sv, ( lom_ix ( ( i * 0x1d84 + 0x5068 ) ) - 20584 ) / 7556 * 8384 + 32256).f4bce20(fp);
        }
    }
    int m1 = -1;
    f539660(&m1, 4, 1, fp);
    for (i = 0; i < 8; i++) {
        int v = (*(int *)((char *)this + ((lom_ix((i) * 0x1d84) - 0) / 7556 * 8384 + 0) + (38144)));
        if (v < 0)
            v = ((E2Q524 *)&g_5cd2ec)->f524340((*(int *)((char *)this + ((lom_ix((i) * 0x1d84) - 0) / 7556 * 8384 + 0) + (38136))), (*(int *)((char *)this + (lom_cm(lom_offmap6346_v, lom_offmap6346_s, 6346, 0 + lom_ix((0x4fcc + i * 4))) - 0))));
        f539660(&v, 4, 1, fp);
    }
    f539660(g_55b198, 8, 1, fp);
    ((E2Sv *)&region_map)->region_map_write(fp);
    pr.f487650(f53ac20(fp));
    f539660(g_55b1a0, 8, 1, fp);
    SV(E2Sv, 31312).tick_alarm_list_save(fp);
    SV(E2Sv, 31344).turn_alarm_list_save(fp);
    SV(E2Sv, 31376).event_alarm_list_save(fp);
    SV(E2Sv, 31400).move_alarm_list_save(fp);
    SV(E2Sv, 31424).discover_alarm_list_save(fp);
    SV(E2Sv, 31448).champion_brain_list_save(fp);
    pr.f487650(f53ac20(fp));
#ifdef __LP64__
    return lom_save_close(fp);
#else
    f5394d0(fp);
    return 1;
#endif
}

#ifdef __LP64__
extern char g_lom_app[] __asm__("_g_584ae8");
extern int local_player_record_index, net_multiplayer_flag;
extern int g_5a8078[];
extern char g_lom_state[] __asm__("_g_5aa12c");
struct LomOpenDialogs {
    char p[0x25318];
    char lom_gap_0[1440]; void **head;
};
struct LomSaveName {
    char *save_temp_file_path(int sel, int arg) __asm__("__ZN4E4Fn19save_temp_file_pathEii");
};

extern "C" void lom_autosave_fresh(void) { lom_autosave_due = 1; }

/* Called between two frames of the outermost loop, so no script, battle step or modal box is part way through. */
extern "C" void lom_autosave_tick(void)
{
    static int last = -1;
    if (!lom_fix(FIX_AUTOSAVE) || net_multiplayer_flag != 0 || g_5a8078[local_player_record_index << 8] != 2)
        return;
    void **top = ((LomOpenDialogs *)g_lom_app)->head;
    if (!top || *top)
        return;
    int player = *(int *)(g_lom_state + 166400);
    if (player != g_5a7d90[local_player_record_index].f0)
        return;
    int turn = *(int *)(g_lom_state + 32140);
    int key = turn * 16 + player;
    if (key == last && !lom_autosave_due)
        return;
    const char *name = ((LomSaveName *)g_lom_app)->save_temp_file_path(0, -1);
    if (name[0] != 's')
        return;
    last = key;
    lom_autosave_due = 0;
    lom_save_quiet = 1;
    int ok = ((E2Sv *)g_lom_state)->save_game("savegame/lastsave.tmp");
    lom_save_quiet = 0;
    if (ok)
        ok = lom_path_rename("savegame/lastsave.tmp", name) == 0;
    if (!ok)
        lom_path_remove("savegame/lastsave.tmp");
    SDL_Log("autosave: turn %d player %d %s", turn, player, ok ? "written" : "FAILED, the last one is kept");
}
#endif
