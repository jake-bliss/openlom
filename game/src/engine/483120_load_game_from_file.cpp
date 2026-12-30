#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap6346.h"

#include "../../include/lom/lom.h"
#include "j1.h"
#ifdef __LP64__
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
#define LDF() do { lom_dbg_tn("ldfail", k, __LINE__, f0, 0); goto fail; } while (0)
#define LDLOG(a, b, c) lom_dbg_tn("ldstep", a, b, c, 0)
extern "C" int feof(void *);
#define AT_EOF(f) feof((void *)(f))
#else
#define LDF() goto fail
#define LDLOG(a, b, c) ((void)0)
#define AT_EOF(f) (*(unsigned char *)((f) + 0xc) & 0x10)
#endif
extern "C" int f5394d0(void *fp);
extern "C" int f53ac20(void *fp);
extern "C" int __cdecl f53aa30(const char *a, const char *b, int n);
extern "C" int f548ec0(void *);
extern "C" int f548e10(int);
extern "C" int f5397f0(void *, int, int, void *);
extern "C" void *memset(void *, int, unsigned);
#pragma intrinsic(memset)
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);
#include "../../include/lom/direct.h"
#ifdef __LP64__
#define J1FP char *
#define J1FPN lom_iptr
#else
#define J1FP int
#define J1FPN int
#endif
struct __attribute__((aligned(8))) J1Pr483120 {
    int a; char lom_gap_0[4]; int  b; char lom_gap_1[4]; int  cap; int  pos; int  mode;
    J1Pr483120() __asm__("__ZN6G5ProgC1Ev");
    void f4875f0() __asm__("__ZN7G5Prog218progress_bar_closeEv");
    void f487610(int n) __asm__("__ZN7G5Prog318progress_bar_beginEi");
    void f487650(int v) __asm__("__ZN7G5Prog417progress_bar_stepEi");
    ~J1Pr483120() { f4875f0(); }
};
struct J1Sub483120 {
    int map_read_cells(J1FP, int) __asm__("__ZN5G7Map14map_read_cellsEPii");
    int map_read_loc_flags(J1FP) __asm__("__ZN5G7Map18map_read_loc_flagsEPi");
    int scenario_flags_read(J1FP) __asm__("__ZN4G9Fl19scenario_flags_readEPv");
    void scenario_flags_reset() __asm__("__ZN4G9Fl20scenario_flags_resetEv");
    int f4f7120(J1FP, int, int) __asm__("__ZN7TableB96load_aEPvii");
    int sel_load_from_file(J1FP) __asm__("__ZN5G12Z718sel_load_from_fileEPv");
    int polymorph_table_load(J1FP) __asm__("__ZN5G12LC20polymorph_table_loadEPv");
    int quest_list_read(J1FP) __asm__("__ZN4G8Ar15quest_list_readEPv");
    int f4bcbd0(J1FP) __asm__("__ZN4D4Tn11player_loadEPv");
    void player_set_leader_unit_type(int) __asm__("__ZN4G8Tn27player_set_leader_unit_typeEi");
    int f4c7450(J1FP) __asm__("__ZN4G9Tq15region_map_readEPi");
    int tick_alarm_list_load(J1FP) __asm__("__ZN8G1BListA20tick_alarm_list_loadEPi");
    int turn_alarm_list_load(J1FP) __asm__("__ZN8G1BListB20turn_alarm_list_loadEPi");
    int event_alarm_list_load(J1FP) __asm__("__ZN8G1BListC21event_alarm_list_loadEPi");
    int move_alarm_list_load(J1FP) __asm__("__ZN8G1CListA20move_alarm_list_loadEPi");
    int discover_alarm_list_load(J1FP) __asm__("__ZN8G1CListB24discover_alarm_list_loadEPi");
    int champion_brain_list_load(J1FP) __asm__("__ZN8G1CListC24champion_brain_list_loadEPi");
    void f4a4be0(void *) __asm__("__ZN4MapY9fn_4a4be0El");
    void f4a9ca0(int) __asm__("__ZN3Map10notify_locEi");
    void f4a6470() __asm__("__ZN3Map14clear_entitiesEv");
    void f4ef2e0() __asm__("__ZN4G9Nl7f4ef2e0Ev");
    void f4bbb70(int *, int *) __asm__("__ZN10E2Tn4bbb7023player_find_leader_slotEPiS0_");
    int f524340(int, int) __asm__("__ZN7G12Pool7f524340Eii");
    J1FP f4fe6e0(J1FPN) __asm__("__ZN5G10Op21file_open_local_or_cdEPc");
    void f5047d0(const char *) __asm__("__ZN4G10N10nop_5047d0Ei");
};
struct J1T483120 : J1Sub483120 {
    char p0[0x15b0 - 1];
    int f15b0;
    char p15b4[0x15d8 - 0x15b4];
    int f15d8;
    char p15dc[0x1d84 - 0x15dc];
};
struct __attribute__((aligned(8))) J1Ld483120 {
    int f0;
    char pad4[0x8c - 4];
    char lom_gap_0[100]; int f8c;
    char lom_gap_1[4]; char pad90[0xa4 - 0x90];
    char lom_gap_2[20]; int fa4;
    char pad[0x5068 - 0xa8];
    J1T483120 tab[16];
    char pad2[0x2400];
    int f483a10(J1FP, void *, void *) __asm__("__ZN5G5GsH16save_header_readEPvPcS1_");
    int load_game_from_file(J1FPN fp);
};
#define SV(t, o) (*(t *)((char *)this + (o)))
#define SVP(i, o) (*(int *)((char *)this + (i) * 0x1d84 + (o)))
#define TABP(i) ((J1T483120 *)&SVP(i, 0x5068))
#define SUB(o) ((J1Sub483120 *)((char *)this + (o)))
#define GSUB(a) ((J1Sub483120 *)(a))
#ifdef __LP64__
extern "C" void lom_autosave_fresh(void);
extern "C" int lom_state_gate(void *file, char *why, int why_size);
extern "C" void lom_state_gate_done(int loaded);
#endif
int J1Ld483120::load_game_from_file(J1FPN fp)
{
    int ok = 1;
#ifdef __LP64__
    int stepBefore = SV(int, 29408);
    __typeof__(f8c) sideBefore = f8c;
    __typeof__(f0) versionBefore = f0;
#endif
    SV(int, 29408) = 0;
    if (*(int *)((char *)&g_5a8078 + (local_player_record_index << 10)) == 3)
        f8c = 2;
    else
        f8c = 1;
    int savedMode = *(int *)((char *)&g_5a8078 + (local_player_record_index << 10));
    f0 = 0;
    J1FP f = GSUB(&g_584ae8)->f4fe6e0(fp);
    if (!f) {
        LDLOG(-1, 0, 0);
        return 0;
    }
#ifdef __LP64__
    char why[200];
    if (!lom_state_gate((void *)f, why, sizeof why)) {
        f5394d0((void *)f);
        SV(int, 29408) = stepBefore;
        f8c = sideBefore;
        f0 = versionBefore;
        return 0;
    }
#endif
    int h = f548e10(f548ec0((void *)f));
    fa4 = h;
    J1Pr483120 pr;
    pr.f487610(h);
    SUB(168408)->f4ef2e0();
    char tag[8];
    int order[8];
    struct Fr { int a, b; int arr[8]; } fr;
    char buf[0x240];
    int i, v;
    for (;;) {
        pr.f487650(f53ac20((void *)f));
        if (f5397f0(tag, 8, 1, (void *)f) != 1)
            tag[0] = 0;
        if (AT_EOF(f)) {
            f5394d0((void *)f);
            for (i = 0; i < 16; i++) {
                (*(int *)((char *)this + ((lom_ix((i) * 0x1d84) - 0) / 7556 * 8384 + 0) + (38176))) &= ~0x18;
            }
            J1Sub483120 *A = SUB(29616);
            A->f4a4be0((char *)this + (31024));
            A->f4a9ca0(1);
            *(int *)((char *)&g_5a8078 + (local_player_record_index << 10)) = savedMode;
            GSUB(&g_5ae958)->f4a6470();
            for (i = 0; i < 16; i++)
                ((J1T483120 *)&(*(int *)((char *)this + ((lom_ix((i) * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256))))->f4bbb70(&fr.b, &fr.a);
            lom_cst(8, &((*(int *)((char *)this + (166408)))),  (lom_game_ticks(1)));
#ifdef __LP64__
            lom_autosave_fresh();
            lom_state_gate_done(1);
#endif
            return 1;
        }
        int k;
        LDLOG(tag[0], tag[1], f0);
        for (k = 0; k < 9; k++) {
            if (f53aa30(tag, g_55b168 + k * 8, 7) == 0)
                break;
        }
        if (k == 9)
            break;
        LDLOG(k, f53ac20((void *)f), f0);
        const char *msg = 0;
        switch (k) {
        case 8:
            if (!f483a10(f, (char *)this + (2116), buf))
                LDF();
            {
                char c = SV(char, 2163);
                SV(char, 2161) = 1;
                if (c > 1)
                    c = 1;
                SV(char, 2161) = c;
                char d = SV(char, 2162);
                if (c <= d)
                    c = d;
                SV(char, 2161) = c;
            }
            break;
        case 0:
            if (!SUB(29616)->map_read_cells(f, 1)) {
                msg = "error loading map\r\n";
                goto err;
            }
            if (f0 >= 0x32) {
                if (!SUB(29616)->map_read_loc_flags(f)) {
                    msg = "error loading LoadFlags\r\n";
                    goto err;
                }
                if (f0 >= 0x64) {
                    if (!SUB(30760)->scenario_flags_read(f))
                        LDF();
                } else
                    SUB(30760)->scenario_flags_reset();
            }
            break;
        case 1:
            if (!SUB(29656)->f4f7120(f, 0, 0))
                LDF();
            break;
        case 2:
            if (!GSUB(&g_584ae8)->sel_load_from_file(f)) {
                msg = "error loading users\r\n";
                goto err;
            }
            break;
        case 3:
            if (f5397f0((char *)this + (32140), 4, 1, (void *)f) != 1)
                LDF();
            if (f5397f0((char *)this + (32144), 4, 1, (void *)f) != 1)
                LDF();
            if (f5397f0((char *)this + (166400), 4, 1, (void *)f) != 1)
                LDF();
            if (f0 >= 0x50) {
                if (!SUB(168824)->polymorph_table_load(f)) {
                    msg = "error loading unit history\r\n";
                    goto err;
                }
            }
            if (f0 >= 0x52) {
                if (f5397f0((char *)this + (32048), 4, 1, (void *)f) != 1)
                    LDF();
                if (f5397f0((char *)this + (32080), 4, 1, (void *)f) != 1)
                    LDF();
            } else {
                SV(int, 32048) = 1;
                SV(int, 32080) = 1;
            }
            if (f0 >= 0x57) {
                if (f5397f0((char *)this + (32084), 0x20, 1, (void *)f) != 1)
                    LDF();
            }
            if (f0 >= 0x61) {
                if (f5397f0((char *)this + (31504), 4, 1, (void *)f) != 1)
                    LDF();
                if (!SUB(31472)->quest_list_read(f))
                    LDF();
            }
            if (f0 >= 0x69) {
                if (f5397f0((char *)this + (168944), 0xc8, 1, (void *)f) != 1)
                    LDF();
            }
            if (f0 >= 0x6c) {
                if (f5397f0((char *)this + (169144), 4, 1, (void *)f) != 1)
                    LDF();
            }
            break;
        case 4:
            for (i = 0; i < 16; i++) {
                (*(int *)((char *)this + ((lom_ix((i) * 0x1d84) - 0) / 7556 * 8384 + 0) + (38176))) &= ~1;
            }
            for (;;) {
                if (f5397f0(&i, 4, 1, (void *)f) != 1)
                    LDF();
                if (i == -1)
                    break;
                if (i < 0 || i >= 16) {
                    msg = "error loading players\r\n";
                    goto err;
                }
                if (!((J1T483120 *)&(*(int *)((char *)this + ((lom_ix((i) * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256))))->f4bcbd0(f)) {
                    msg = "error loading player\r\n";
                    goto err;
                }
            }
            if (f0 >= 0x5e) {
                for (i = 0; i < 8; i++) {
                    if (f5397f0(&v, 4, 1, (void *)f) != 1)
                        LDF();
                    if (!((*(int *)((char *)this + ((lom_ix((i) * 0x1d84) - 0) / 7556 * 8384 + 0) + (38176))) & 1))
                        ((J1T483120 *)&(*(int *)((char *)this + ((lom_ix((i) * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256))))->player_set_leader_unit_type(v);
                }
                if (f0 >= 0x5f)
                    ok = 0;
            }
            if (ok) {
                int m = -1;
                memset(fr.arr, 0, sizeof(fr.arr));
                order[0] = 0; order[1] = 6; order[2] = 3; order[3] = 5;
                order[4] = 1; order[5] = 7; order[6] = 2; order[7] = 4;
                for (i = 0; i < 8; i++) {
                    if ((*(int *)((char *)this + ((lom_ix((i) * 0x1d84) - 0) / 7556 * 8384 + 0) + (38176))) & 1) {
                        int q = (*(int *)((char *)this + ((lom_ix((i) * 0x1d84) - 0) / 7556 * 8384 + 0) + (38136)));
                        if (q >= 0 && q < 8) {
                            fr.arr[q] = 1;
                            if (m < 0)
                                m = q;
                        }
                    }
                }
                if (m < 0)
                    m = 0;
                int s = 0;
                for (int j = 0; j < 8; j++) {
                    if (m == order[j]) {
                        s = j;
                        break;
                    }
                }
                for (i = 0; i < 8; i++) {
                    if (!((*(int *)((char *)this + ((lom_ix((i) * 0x1d84) - 0) / 7556 * 8384 + 0) + (38176))) & 1)) {
                        int e = 0;
                        for (int c = 0; c < 8; c++) {
                            int slot = order[(c + s) % 8];
                            if (fr.arr[slot] == 0) {
                                e = slot;
                                fr.arr[e] = 1;
                                break;
                            }
                        }
                        ((J1T483120 *)&(*(int *)((char *)this + ((lom_ix((i) * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256))))->player_set_leader_unit_type(((J1Sub483120 *)(&g_5cd2ec))->f524340(e, (*(int *)((char *)this + (lom_cm(lom_offmap6346_v, lom_offmap6346_s, 6346, 0 + lom_ix((0x4fcc + i * 4))) - 0)))));
                    }
                }
            }
            break;
        case 5:
            if (!f5397f0(this, 4, 1, (void *)f)) {
                msg = "error loading x\r\n";
                goto err;
            }
            break;
        case 6:
            if (!GSUB(&region_map)->f4c7450(f)) {
                msg = "error loading region_list\r\n";
                goto err;
            }
            break;
        case 7:
            if (!SUB(31312)->tick_alarm_list_load(f)) {
                msg = "error loading tick_alarm_list\r\n";
                goto err;
            }
            if (!SUB(31344)->turn_alarm_list_load(f)) {
                msg = "error loading turn_alarm_list\r\n";
                goto err;
            }
            if (!SUB(31376)->event_alarm_list_load(f)) {
                msg = "error loading event_alarm_list\r\n";
                goto err;
            }
            if (!SUB(31400)->move_alarm_list_load(f)) {
                msg = "error loading move_alarm_list\r\n";
                goto err;
            }
            if (f0 >= 0x45) {
                if (!SUB(31424)->discover_alarm_list_load(f)) {
                    msg = "error loading discover_alarm_list\r\n";
                    goto err;
                }
            }
            if (f0 >= 0x46) {
                if (!SUB(31448)->champion_brain_list_load(f)) {
                    msg = "error loading champion_brain_list\r\n";
                    goto err;
                }
            }
            break;
        }
        continue;
    err:
        LDLOG(k, 999, f0);
        GSUB(&g_584ae8)->f5047d0(msg);
        break;
    fail:
        break;
    }
    f5394d0((void *)f);
#ifdef __LP64__
    lom_state_gate_done(0);
#endif
    return 0;
}
