#include "../../include/lom/unit.h"
extern char eng_dbg_file[];
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");
void *__stdcall eng_dbg_alloc(int, const char *, int, int) __asm__("_lom_storm_SMemAlloc");
struct G1BNodeC {
    int w[26];
    int idx;
    G1BNodeC *next;
    G1BNodeC() __asm__("__lom_thisret___ZN4G1BT21time_node_ctor_40c580Ev");
    ~G1BNodeC();
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct G1BListC {
    G1BNodeC *head;
    G1BNodeC *pool;
    int cnt;
    int mode;
    G1BNodeC *event_alarm_node_alloc();
};
G1BNodeC *G1BListC::event_alarm_node_alloc()
{
    G1BNodeC *n = pool;
    if (n == 0)
        return new G1BNodeC;
    pool = n->next;
    return n;
}
