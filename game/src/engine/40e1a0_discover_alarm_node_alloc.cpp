#include "../../include/lom/unit.h"
extern char eng_dbg_file[];
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");
void *__stdcall eng_dbg_alloc(int, const char *, int, int) __asm__("_lom_storm_SMemAlloc");
struct G1CNodeB {
    int w[16];
    char lom_gap_0[64]; G1CNodeB *next;
    int idx;
    G1CNodeB() __asm__("__lom_thisret___ZN13G1CNode40dcd09tu_40dcd0Ev");
    ~G1CNodeB();
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct G1CListB {
    G1CNodeB *head;
    G1CNodeB *pool;
    int cnt;
    int mode;
    G1CNodeB *discover_alarm_node_alloc();
};
G1CNodeB *G1CListB::discover_alarm_node_alloc()
{
    G1CNodeB *n = pool;
    if (n == 0)
        return new G1CNodeB;
    pool = n->next;
    return n;
}
