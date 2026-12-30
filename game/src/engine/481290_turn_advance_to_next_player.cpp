#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/hud_time.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
extern "C" void lom_vmt_player(int);
#endif
extern char player_table[];
struct D3Vm481290 {
    char p00[0x50];
    char lom_gap_0[80]; int *f50;
    int f54;
    char p58[0x38];
    char lom_gap_1[20]; int f90;
    char lom_gap_2[4]; char p94[0x10];
    char lom_gap_3[16]; int fa4;
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void f4d05e0(int a, lom_svpay b) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
    void f4d09a0(int a, lom_svpay b, int c) __asm__("__ZN10GameScript12exec_checkedEj9lom_svpayi");
};
struct D3Gs481290 {
    char p0[0x4848];
    char tbl[1];
    int turn_advance_to_next_player();
    void map_region_update_ownership() __asm__("__ZN4G9Cv27map_region_update_ownershipEv");
    void f481f10() __asm__("__ZN5G5Gs716turn_timer_startEv");
};
struct D3Pl481290 {
    int f508150() __asm__("__ZN6G11Gr315grid_any_508150Ev");
    void f4bb180() __asm__("__ZN5D4Cls15cls_tick_4bb180Ev");
    void f4bcb00() __asm__("__ZN4G8Tn7f4bcb00Ev");
    void f4bb460() __asm__("__ZN4G8Tn7f4bb460Ev");
};
extern D3Vm481290 *game_script_vm;
extern int local_player_record_index;
extern int g_5a7d44;
extern int g_5a7d48;
extern int g_5a7d24;
extern int g_5a7d28;
extern ResMgr g_5a9ddc;
int D3Gs481290::turn_advance_to_next_player()
{
    int cur = *(int *)((char *)this + (166400)) + 1;
    int n;
    for (int i = 0; i < 16; i++, cur++) {
        n = cur % 16;
        if ((*((char *)this + (38176) + ((lom_ix(n * 0x1d84) - 0) / 7556 * 8384 + 0)) & 1) != 0)
            break;
    }
#ifdef __LP64__
    lom_dbg_tn("Znext", cur - 1 - n + n, n, cur, 0);
    lom_vmt_player(n);
#endif
#ifdef __LP64__
    /* A Restart that loads no save leaves no table of things on the map, and the turn loops below read it unchecked. */
    if (((EntityTable *)((char *)this + (29656)))->slots == 0)
        return 0;
#endif
    if (*(int *)((char *)this + (166400)) != n) {
        EntityTable *t = (EntityTable *)((char *)this + (29656));
        t->lst_each_4f7930();
        t->time_scan_481240();
        if (n < *(int *)((char *)this + (166400))) {
            map_region_update_ownership();
            *(int *)((char *)this + (32140)) = *(int *)((char *)this + (32140)) + 1;
        }
        if (*(volatile int *)((char *)this + (166400)) == g_5a7d90[local_player_record_index].f0)
            g_5a9ddc.f4ba940();
        *(int *)((char *)this + (166400)) = n;
        D3Pl481290 *p = (D3Pl481290 *)((char *)this + (32256) + ((lom_ix(n * 0x1d84) - 0) / 7556 * 8384 + 0));
        p->f4bb180();
        t->clear_flag_bit();
        t->fn_4f7770();
        t->lst_each_4f7800();
        t->lst_each_4f7850();
        t->lst_each_4f7890();
        t->lst_each_4f78e0();
        p->f4bcb00();
        p->f4bb460();
        ((ResMgr *)((char *)this + (31448)))->f40f460(game_script_vm);
    }
    if (*(volatile int *)((char *)this + (166400)) == g_5a7d90[local_player_record_index].f0)
        g_5a9ddc.f4ba870();
    g_584ae8.sel_player(*(int *)((char *)this + (166400)), 0);
    game_script_vm->f4d05e0(g_5a7d44, LOM_GPAY(g_5a7d48));
    ((ResMgr *)((char *)this + (31344)))->turn_alarm_list_run(game_script_vm, *(int *)((char *)this + (32140)), *(int *)((char *)this + (166400)));
    f481f10();
    lom_iptr pl = *(int *)((char *)this + (166400));
    if (pl < 0 || pl > 15)
        pl = 0;
    else
        pl = ( ( lom_ix ( pl * 0x1d84 ) - 0 ) / 7556 * 8384 + 0 ) + LOM_P2I(&player_table);
    if (pl != 0) {
        if ((LOM_I2P(D3Pl481290 *, pl))->f508150() != 0 && g_5a7d24 != 0) {
            int v = *LOM_I2P(int *, pl + ( 5872 ));
            D3Vm481290 *vm = game_script_vm;
            if (vm->f54 == 0) {
                vm->f90 = 3;
                vm->f4d4550();
                vm->f90 = 0;
                vm->fa4 = 0;
            } else {
                int *s = vm->f50;
                int sp = vm->f54 - 1;
                vm->f54 = sp;
                lom_cst(8, &(s[(((lom_ix(sp * 2) * 4 - -8) / 8 * 16 + -16) / 4)]),  (1));
                lom_cst(8, &(s[(((lom_ix(sp * 2 + 1) * 4 - -4) / 8 * 16 + -8) / 4)]),  (v));
            }
            vm = game_script_vm;
            if (vm->f54 == 0) {
                vm->f90 = 3;
                vm->f4d4550();
                vm->f90 = 0;
                vm->fa4 = 0;
            } else {
                int sp = vm->f54 - 1;
                vm->f54 = sp;
                int *s = vm->f50;
                lom_cst(8, &(s[(((lom_ix(sp * 2) * 4 - -8) / 8 * 16 + -16) / 4)]),  (1));
                lom_cst(8, &(s[(((lom_ix(sp * 2 + 1) * 4 - -4) / 8 * 16 + -8) / 4)]),  (-1));
            }
            game_script_vm->f4d09a0(g_5a7d24, LOM_GPAY(g_5a7d28), -2);
        }
    }
    return 1;
}
