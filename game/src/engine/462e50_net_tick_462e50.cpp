#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_script.h"
#include "../../include/lom/lp64.h"
struct __attribute__((aligned(8))) G3NEnt {
    int tick;
    G3DSv v;
};
struct G3NC {
    int f481b40() __asm__("__ZN6G5Gs8216all_ready_481b40Ev");
    void f488540() __asm__("__ZN6G5GsAJ20net_apply_cmd_488540Ev");
    void f45c7b0() __asm__("__ZN9G3MCombat19combat_send_end_msgEv");
};
struct __attribute__((aligned(8))) G3NN {
    char p[0x390];
    char lom_gap_0[16]; int f390;
    int net_local_computer_id() __asm__("__ZN3G8N21net_local_computer_idEv");
};
extern G3NC g_5aa12c;
extern G3NN *network_session;
extern int g_5577c8;
extern int g_5af134;
extern unsigned net_tick;
extern int g_5ae8c4;
struct __attribute__((aligned(8))) G3NTick {
    int f0;
    int f4;
    char p8[4];
    int fc;
    char p10[0x49c - 0x10];
    G3DSv cur;
    char p4a4[0x4ac - 0x4a4];
    char lom_gap_0[8]; G3NEnt arr[1];
    char pad[0x5d8 - 0x4ac - 12];
    char lom_gap_1[288]; G3DSv cur2;
    int n;
    void net_tick_462e50(int);
};
void G3NTick::net_tick_462e50(int)
{
    if (f0 != 0) {
        g_5577c8 = f4;
        G3DSv v = cur;
        if ((char)v.tag == 6 && (v.tag & 0x100) == 0) game_script_vm->f4d09a0(v.tag, LOM_SVSTORED(v.i), 0);
        fc = -1;
        f0 = 0;
        return;
    }
    if (g_5af134 != fc) {
        int i;
        for (i = 0; i < n; i++) {
            G3NEnt *e = (G3NEnt *)((char *)arr + ((lom_ix(i * 12) - 0) / 12 * 24 + 0));
            if (e->tick == g_5af134) {
                G3DSv v = e->v;
                if ((char)v.tag == 6 && (v.tag & 0x100) == 0) {
                    g_5577c8 = f4;
                    game_script_vm->f4d09a0(e->v.tag, LOM_SVSTORED(e->v.i), 0);
                }
            }
        }
        G3DSv w = cur2;
        if ((char)w.tag == 6 && (w.tag & 0x100) == 0) {
            g_5577c8 = f4;
            game_script_vm->f4d09a0(cur2.tag, LOM_SVSTORED(cur2.i), 0);
        }
        int ok;
        if (network_session == 0) ok = 1;
        else {
            int x = network_session->f390;
            int y = network_session->net_local_computer_id();
            ok = x == y;
        }
        if (ok && g_5aa12c.f481b40() && net_tick > 0x9c4) {
            if (g_5ae8c4 >= 0) {
                g_5aa12c.f488540();
                fc = g_5af134;
                return;
            }
            g_5aa12c.f45c7b0();
        }
        fc = g_5af134;
    }
}
