#include "../../include/lom/unit.h"
extern char eng_dbg_file[];
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");
void *__stdcall eng_dbg_alloc(int, const char *, int, int) __asm__("_lom_storm_SMemAlloc");
struct G1BNodeA {
    int w[17];
    char lom_gap_0[12]; G1BNodeA *next;
    int idx;
    G1BNodeA() __asm__("__lom_thisret___ZN4G1BT22time_push_frame_40b0b0Ev");
    ~G1BNodeA();
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct G1BListA {
    G1BNodeA *head;
    G1BNodeA *pool;
    int cnt;
    int mode;
    G1BNodeA *cur;
    G1BNodeA *tick_alarm_node_alloc();
};
G1BNodeA *G1BListA::tick_alarm_node_alloc()
{
    G1BNodeA *n = pool;
    if (n == 0)
        return new G1BNodeA;
    pool = n->next;
    return n;
}
