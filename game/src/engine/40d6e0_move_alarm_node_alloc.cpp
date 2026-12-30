#include "../../include/lom/unit.h"
extern char eng_dbg_file[];
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");
void *__stdcall eng_dbg_alloc(int, const char *, int, int) __asm__("_lom_storm_SMemAlloc");
struct G1CNodeA {
    int w[16];
    char lom_gap_0[64]; G1CNodeA *next;
    int idx;
    G1CNodeA() __asm__("__lom_thisret___ZN4G1BT21army_node_ctor_40d2e0Ev");
    ~G1CNodeA();
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct G1CListA {
    G1CNodeA *head;
    G1CNodeA *pool;
    int cnt;
    int mode;
    G1CNodeA *move_alarm_node_alloc();
};
G1CNodeA *G1CListA::move_alarm_node_alloc()
{
    G1CNodeA *n = pool;
    if (n == 0)
        return new G1CNodeA;
    pool = n->next;
    return n;
}
