#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/types/c_g4ccom.h"
#include "../../include/lom/types/c_g5pkf.h"
extern char g_489ee0[] __asm__("__Z24net_packet_compare_orderPiS_");
extern int g_583558;
extern int app_quit_flag;
void f48d000(void) __asm__("__Z22net_debug_overlay_drawv");
void f4b48e0(void) __asm__("__Z9g7_4b48e0v");
void f48a510(void) __asm__("__Z21send_heartbeat_packetv");
void f48c6a0(void) __asm__("__Z23net_collect_acks_48c6a0v");
extern void *g_48a1b0_cb;
struct G5Sub2 { void f437930() __asm__("__ZN4E1Tr10trade_pollEv"); };
struct G5GsAZ : GameState {
    int net_process_messages();
    int f489b50(unsigned k) __asm__("__lom_abi_f051297fea");
    void f48a450(int *p) __asm__("__ZN6G5GsAX18net_packet_deliverEPi");
};
int G5GsAZ::net_process_messages()
{LOM_UNSHIFTED("src/eng/48a1b0_net_process_messages.cpp: layout of $top::$0: not a name clang can look up");
    int any = 0;
    g_583558 = 0;
    if (net_obj != 0)
        net_obj->v30();
    f48d000();
    ((G4CCom *)((char *)lom_gv_5aa12c))->f47c8b0();
    ((G5Sub2 *)((char *)lom_gv_5ccedc))->f437930();
    f4b48e0();
    f48a510();
    G5Q7 *q = &ring;
    struct { int n; int cookie; } it;
    int m;
    it.cookie = q->f5262b0();
    it.n = q->ring_queue_count();
    if (0 < it.n) {
        do {
            int *p = q->ring_queue_iter_next(&it.cookie);
            if (p != 0) {
                ((G5PkF *)p)->net_packet_send_ack();
                if (*((char *)p + 4) == '=')
                    any = 1;
            }
            it.n--;
        } while (it.n != 0);
    }
    if (any != 0 && (m = q->ring_queue_count()) > 0) {
        do {
            int *p = q->f4c4cf0();
            if (*((char *)p + 4) == '=') {
                ((G5PkF *)p)->net_packet_timing_block();
                if (((G5PkF *)p)->net_packet_merge_ack() != 0)
                    goto next;
            }
            q->ring_queue_push(p);
        next:
            m--;
        } while (m != 0);
    }
    q->ring_queue_sort((void *)&g_489ee0);
    int h = q->f5262b0();
    int *p = q->f4c4cf0();
    if (p != 0) {
        while (((G5PkF *)p)->net_packet_is_ready() != 0 && (*(int *)((char *)this + (184328)) != 1 || *((char *)p + 4) == '\\')) {
            int a = *(int *)((char *)p + 0x101);
            int b = f489b50(*(unsigned char *)((char *)p + 4));
            if (a < b)
                a = f489b50(*(unsigned char *)((char *)p + 4));
            *(int *)((char *)p + 0x101) = a;
            f48a450(p);
            if (app_quit_flag != 0)
                return 0;
            h = q->f5262b0();
            p = q->f4c4cf0();
            if (p == 0) {
                f48c6a0();
                return 0;
            }
        }
        q->ring_queue_set_head(h);
    }
    f48c6a0();
    return 0;
}
