#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/script_push.h"
extern ScriptValue net_checksum_proc;
extern int net_checksum_proc_value, g_573428, script_checksum;
struct G7Ck4 { int f48a400() __asm__("__ZN6G5GsAW13net_game_roleEv"); };
void G7Bb::net_post_checksum_packet(int a, int b)
{
    int cnt = n != 0 ? n->net_count_active_computers() : 1;
    if (cnt >= 2) {
        G5Pkt m;
        ((G5PktInit *)&m)->f48cc70(0x5f);
        int val = 0;
        int v8 = 0;
        int v7 = 0;
        int k = ((G7Ck4 *)&g_res)->f48a400();
        if (k != 0 && 0 < k && k <= 2) {
            if ((char)net_checksum_proc.tag == 6 && (net_checksum_proc.tag & 0x100) == 0) {
                game_script_vm->f4d05e0(net_checksum_proc.tag, LOM_GPAY(net_checksum_proc_value));
                G7Un *vm = game_script_vm;
                unsigned t;
                int iv;
                LOM_POP_RAW(vm, t, iv);
                t &= 0xff;
                switch (t) {
                case 4:
                    val = (int)*(float *)&iv;
                    break;
                case 2:
                    val = iv >> 8;
                    break;
                case 1:
                    val = iv;
                    break;
                default:
                    vm->throw_error(0xe);
                }
            }
            v7 = g_573428;
            v8 = script_checksum;
        }
        int who = n != 0 ? n->net_local_computer_id() : 1;
        m.w25 = exe_checksum;
        m.w19 = a;
        m.w21 = net_tick;
        m.w15 = who;
        m.w1d = b;
        m.w31 = val;
        m.w29 = v8;
        m.w2d = v7;
        *(int *)(m.tail + 0) = 0;
        *(int *)(m.tail + 4) = 0;
        ((G5PktSink *)&g_res)->f489b70(&m);
    }
}
