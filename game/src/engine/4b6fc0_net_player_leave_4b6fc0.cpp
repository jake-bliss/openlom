#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern unsigned exit_message_proc, net_exit_message_proc_value;
struct G8V3 {
    char p0[0x50];
    char lom_gap_0[80]; int *st;
    int cnt;
    char p58[0x90 - 0x58];
    char lom_gap_1[20]; int f90;
    char lom_gap_2[4]; char p94[0xa4 - 0x94];
    char lom_gap_3[16]; int fa4;
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void f4d05e0(unsigned a, lom_svpay b) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
};
#define V3 ((G8V3 *)game_script_vm)
struct G8N3 : G8N {
    char q0[0x100 - 4];
    char lom_gap_0[12]; int n;
    char q1[0x390 - 0x104];
    int cur;
    void f4b7f90() __asm__("__ZN4G8Cn7f4b7f90Ev");
};
struct G8Rm3 { int f48a400() __asm__("__ZN6G5GsAW13net_game_roleEv"); };
extern char g_5aa12c3[];
void __cdecl f48c4f0(unsigned b) __asm__("__Z24net_queue_clear_peer_bitj");
void __cdecl f48c6a0(void) __asm__("__Z23net_collect_acks_48c6a0v");
void __cdecl f48cdf0(void) __asm__("__Z15net_stats_resetv");
extern char g_5af194x[];
struct G8M3 {
    char p[0x4b2c];
    G8N3 *pl;
    void net_player_leave(int);
    void f4b6f50(int) __asm__("__ZN1S1fEi$fa5c58ee");
    int net_close() __asm__("__ZN4G7Ow9net_closeEv");
    int net_assign_leader(int, int) __asm__("__ZN7G7Slots17net_assign_leaderEii");
    int f4b6030(int) __asm__("__lom_abi_c8a3ee830c");
    void net_clear_player_wait_bit(int) __asm__("__ZN3G8N25net_clear_player_wait_bitEi");
    void net_resync_player_setup() __asm__("__ZN4G8Cn23net_resync_player_setupEv");
};
#define F21(q) (*(int *)((char *)(q) + 0x21))
#define PLF(i) (*(int *)((char *)&player_table + (i) * 0x1d84 + 0x15dc))
void G8M3::net_player_leave(int pn)
{
    int *s = pl == 0 ? 0 : pl->net_computer_slot_by_id(pn);
    if (s != 0 && s[1] != 0) {
        int h = pl == 0 ? 1 : pl->net_local_computer_id();
        if (pn == h) {
            int i = 1;
            for (;;) {
                int n;
                if (pl == 0 || (n = pl->n) < 1)
                    n = 1;
                if (n < i)
                    break;
                if ((pl == 0 ? 1 : pl->net_local_computer_id()) != i)
                    f4b6f50(i);
                i++;
            }
            net_close();
        } else {
            int pm = pn - 1;
            F21(s) = 1;
            s[1] = 0;
            if (pl == 0 || pl->cur == pn) {
                int f = 0;
                int k = 1;
                do {
                    int n;
                    if (pl == 0 || (n = pl->n) < 1)
                        n = 1;
                    if (n < k)
                        break;
                    int *t = pl == 0 ? 0 : pl->net_computer_slot_by_id(k);
                    if (t != 0 && F21(t) == 0 && t[1] != 0)
                        f = k;
                    k++;
                } while (f == 0);
                if (pl != 0)
                    pl->cur = f;
            }
            int v2 = pn, l4 = 0;
            if (((G8Rm3 *)&g_res)->f48a400() == 2) {
                int w = *(int *)((char *)&g_state + (2560));
                int x = *(int *)((char *)&g_state + (2564));
                l4 = (w < 0 || w > 15) ? *(int *)0x15dc : (*(int *)((char *)&player_table + ((lom_ix((w) * 0x1d84) - 0) / 7556 * 8384 + 0) + (5924)));
                v2 = (x < 0 || x > 15) ? *(int *)0x15dc : (*(int *)((char *)&player_table + ((lom_ix((x) * 0x1d84) - 0) / 7556 * 8384 + 0) + (5924)));
            }
            int j = 0;
            int off = 0;
            do {
                int *r = (off < 0 || off > 0x1d83f) ? 0 : (int *)((char *)&player_table + ((lom_ix(off) - 0) / 7556 * 8384 + 0));
                if (*(int *)((char *)r + (5924)) == pn) {
                    g_state.player_set_ready_flag(j, 1);
                    g_state.net_set_ready_482a20(j, pl == 0 ? 1 : pl->cur, 0);
                }
                off += 0x1d84;
                j++;
            } while (off < 0x1d840);
            if (((G8Rm3 *)&g_res)->f48a400() == 0) {
                bool e;
                if (pl == 0)
                    e = true;
                else {
                    int cu = pl->cur;
                    e = cu == pl->net_local_computer_id();
                }
                if (e) {
                    if (f4b6030(pm) >= 0)
                        net_assign_leader(pm, -1);
                    net_resync_player_setup();
                }
            } else {
                if (current_player == pm)
                    g_state.turn_end_for_player(pm);
                if (((G8Rm3 *)&g_res)->f48a400() == 2 && (l4 == pn || v2 == pn)) {
                    bool e;
                    if (pl == 0)
                        e = true;
                    else {
                        int cu = pl->cur;
                        e = cu == pl->net_local_computer_id();
                    }
                    if (e)
                        g_state.combat_send_end_msg();
                }
            }
            net_clear_player_wait_bit(pn);
            f48cdf0();
            f48c4f0(pn);
            f48c6a0();
            G8V3 *vm = V3;
            if ((char)exit_message_proc == 6 && (exit_message_proc & 0x100) == 0) {
                if (vm->cnt == 0) {
                    vm->f90 = 3;
                    vm->f4d4550();
                    vm->f90 = 0;
                    vm->fa4 = 0;
                } else {
                    int *st = vm->st;
                    int c = vm->cnt - 1;
                    vm->cnt = c;
                    lom_cst(8, &(st[(((lom_ix(c * 2) * 4 - -8) / 8 * 16 + -16) / 4)]),  (1));
                    lom_cst(8, &(st[(((lom_ix(c * 2 + 1) * 4 - -4) / 8 * 16 + -8) / 4)]),  (pm));
                }
                V3->f4d05e0(exit_message_proc, LOM_GPAY(net_exit_message_proc_value));
            }
        }
    }
    if (pl != 0)
        pl->f4b7f90();
}
