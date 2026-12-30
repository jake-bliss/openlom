#include "../../include/lom/unit.h"
extern char eng_dbg_file[];
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");
void *__stdcall eng_dbg_alloc(int, const char *, int, int) __asm__("_lom_storm_SMemAlloc");
struct G1BNodeB {
    int w[22];
    G1BNodeB *next;
    int idx;
    G1BNodeB() __asm__("__lom_thisret___ZN4G1BT21time_node_ctor_40bb10Ev");
    ~G1BNodeB();
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct G1BListB {
    G1BNodeB *head;
    G1BNodeB *pool;
    int cnt;
    int mode;
    G1BNodeB *cur;
    G1BNodeB *turn_alarm_node_alloc();
};
G1BNodeB *G1BListB::turn_alarm_node_alloc()
{
    G1BNodeB *n = pool;
    if (n == 0)
        return new G1BNodeB;
    pool = n->next;
    return n;
}
