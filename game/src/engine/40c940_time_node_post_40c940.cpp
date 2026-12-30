extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
extern char g_5aeea0[];
struct __attribute__((aligned(8))) G1BCp {
    int d[14];
char lom_gap_0[56]; };
int __stdcall time_node_post_40c940(G1BNodeC *src)
{
    G1BNodeC n;
    *(G1BCp *)&n = *(G1BCp *)src;
    ((G1BListC *)&g_5aeea0)->event_alarm_list_insert(&n, n.idx, 1, 0, 0);
    return 1;
}
