#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#ifdef __LP64__
extern char net_packet_queue[];
struct G5Q5 { int f5262b0() __asm__("__ZN6G12Set7f5262b0Ev"); int ring_queue_count() __asm__("__ZN6G9Ring16ring_queue_countEv"); lom_iptr ring_queue_iter_next(int *c) __asm__("__ZN6G9Ring20ring_queue_iter_nextEPi"); };
int net_count_acks_48c7f0(void)
{
    int r = 0;
    int c = ((G5Q5 *)&net_packet_queue)->f5262b0();
    int n = ((G5Q5 *)&net_packet_queue)->ring_queue_count();
    while (0 < n) {
        lom_iptr e = ((G5Q5 *)&net_packet_queue)->ring_queue_iter_next(&c);
        if (e != 0) {
            lom_iptr q = ((G5PkH *)e)->f48c2b0();
            if (q != 0 && *(char *)(e + 7) == 2 && *(int *)(q + 4) != 0)
                r = r + 1;
            n = n - 1;
        }
    }
    return r;
}
#else
extern char net_packet_queue[];
struct G5Q5 { int f5262b0(); int ring_queue_count(); int ring_queue_iter_next(int *c); };
int net_count_acks_48c7f0(void)
{
    int r = 0;
    int c = ((G5Q5 *)&net_packet_queue)->f5262b0();
    int n = ((G5Q5 *)&net_packet_queue)->ring_queue_count();
    while (0 < n) {
        int e = ((G5Q5 *)&net_packet_queue)->ring_queue_iter_next(&c);
        if (e != 0) {
            int q = ((G5PkH *)e)->f48c2b0();
            if (q != 0 && *(char *)(e + 7) == 2 && *(int *)(q + 4) != 0)
                r = r + 1;
            n = n - 1;
        }
    }
    return r;
}
#endif
