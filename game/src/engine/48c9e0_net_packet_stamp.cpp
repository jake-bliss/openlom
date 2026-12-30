#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern int g_5af150;
extern unsigned net_saved_frame;
struct G5ResW { int f48a400() __asm__("__ZN6G5GsAW13net_game_roleEv"); };
struct G5PkO { unsigned *f48c2b0() __asm__("__ZN5G5PkF23net_packet_timing_blockEv"); unsigned f48cb80() __asm__("__ZN5G5PkM19net_packet_ack_maskEv"); void f48c050() __asm__("__ZN5G5PkG20net_tick_note_48c050Ev"); void net_packet_stamp(); };
void G5PkO::net_packet_stamp()
{
    unsigned *p = f48c2b0();
    if (p != 0 && *((char *)this + 4) != '=') {
        p[2] = net_tick;
        *p = 0xfffffffe;
        p[1] = 0;
        int c = ((G5ResW *)&g_res)->f48a400();
        int ok = c == 2 || (c = ((G5ResW *)&g_res)->f48a400(), c == 1);
        if (ok) {
            unsigned mask = 0;
            int i = 1;
            for (;;) {
                int n;
                G5NetW *nw = (G5NetW *)network_session;
                if (nw == 0 || (n = nw->f100) < 1)
                    n = 1;
                if (i > n)
                    break;
                if (nw != 0)
                    n = nw->net_local_computer_id();
                else
                    n = 1;
                if (i != n) {
                    int *e;
                    nw = (G5NetW *)network_session;
                    if (nw != 0)
                        e = nw->net_computer_slot_by_id(i);
                    else
                        e = 0;
                    if (e != 0 && e[1] != 0)
                        mask = mask | 1 << i;
                }
                i = i + 1;
            }
            unsigned a = f48cb80();
            p[1] = a & mask;
            f48c050();
            switch (*((unsigned char *)this + 4)) {
            case 0x13:
            case 0x14:
            case 0x1f:
            case 0x32:
                *p = net_saved_frame;
                if (*((char *)this + 4) != 0x1f) {
                    if (*((char *)this + 4) != '2')
                        return;
                    p[1] = 0;
                    return;
                }
                break;
            default:
                return;
            case 0x3e:
                *p = 0;
                return;
            case 0x41:
                if (!(g_5af150 > 0))
                    return;
                *p = net_tick;
            }
            p[1] = 0;
        }
    }
}
