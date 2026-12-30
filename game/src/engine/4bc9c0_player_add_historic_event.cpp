#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
struct G8Nd {
    int w[8];
    G8Nd *next;
    G8Nd() __asm__("__lom_thisret___ZN4G11Z14clear20_50b770Ev");
    int f50b940(G8Nd *o) __asm__("__ZN5G11Ac19history_event_mergeEPS_");
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct G8TnN {
    char p[0xd24];
    char lom_gap_0[68]; G8Nd *head;
    int player_add_historic_event(G8Nd *s);
};
int G8TnN::player_add_historic_event(G8Nd *s)
{
    for (G8Nd *p = head; p != 0; p = p->next) {
        if (p->f50b940(s) != 0)
            return 1;
    }
    G8Nd *n = new G8Nd;
    if (n == 0)
        return 0;
    *n = *s;
    n->next = head;
    head = n;
    return 1;
}
