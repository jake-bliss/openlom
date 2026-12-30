#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern EntityTable map_entity_table;
extern char g_5cd18c[];
struct __attribute__((aligned(8))) G5NetB {
    char p0[0x100];
    char lom_gap_0[16]; int f100;
    char p104[0x390 - 0x104];
    int f390;
    int net_local_computer_id() __asm__("__ZN3G8N21net_local_computer_idEv");
    char *net_computer_slot_by_id(int i) __asm__("__ZN3G8N23net_computer_slot_by_idEi");
};
struct G5Obj2 { void polymorph_table_clear() __asm__("__ZN5G12LC21polymorph_table_clearEv"); };
struct G5Obj3 { int f4b1e60(void *a, void *b, int c) __asm__("__lom_abi_3535daa0f9"); };
int f48c420(int k) __asm__("__Z18net_queue_has_typej");
struct G5GsO : GameState { int net_xfer_begin_483d30(int u1, int u2); };
int G5GsO::net_xfer_begin_483d30(int u1, int u2)
{
    G5Pkt m;
    map_entity_table.clear();
    ((G5Obj2 *)&g_5cd18c)->polymorph_table_clear();
    int same;
    if (network_session != 0) {
        int a = ((G5NetB *)network_session)->f390;
        int b = ((G5NetB *)network_session)->net_local_computer_id();
        same = a == b;
    } else {
        same = 1;
    }
    if (same && *(int *)((char *)this + (32200)) == 0) {
        if (f48c420(0x5e) == 0) {
            ((G5PktInit *)&m)->f48cc70(0x5e);
            if (((G5Obj3 *)((char *)this + (2116)))->f4b1e60(&m.w15, &m.w19, 1) != 0) {
                *(int *)((char *)this + (32200)) = 1;
                unsigned mask = 0;
                int i = 1;
                G5NetB *n = (G5NetB *)network_session;
                for (;;) {
                    int c;
                    if (n == 0 || (c = n->f100) < 1)
                        c = 1;
                    if (i > c)
                        break;
                    if (n != 0) {
                        c = n->net_local_computer_id();
                        n = (G5NetB *)network_session;
                    } else {
                        c = 1;
                    }
                    if (i != c) {
                        char *r;
                        if (n != 0) {
                            r = n->net_computer_slot_by_id(i);
                            n = (G5NetB *)network_session;
                        } else {
                            r = 0;
                        }
                        if (r != 0 && *(int *)(r + 4) != 0)
                            mask |= 1 << i;
                    }
                    i++;
                }
                *(unsigned *)((char *)this + (32208)) = mask;
                *(unsigned *)((char *)this + (32204)) = mask;
                ((G5PktSink *)&g_res)->f489b70(&m);
            }
        }
    }
    return 1;
}
