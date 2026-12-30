#include "../../include/lom/unit.h"
extern char eng_dbg_file[];
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");
void *__stdcall eng_dbg_alloc(int, const char *, int, int) __asm__("_lom_storm_SMemAlloc");
struct G2dNode {
    int w[7];
    G2dNode *next;
    G2dNode() __asm__("__lom_thisret___ZN5G12Ob7f526bf0Ev");
    ~G2dNode();
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct G2dPool {
    G2dNode *free;
    G2dNode *unit_modifier_pool_alloc_node();
};
G2dNode *G2dPool::unit_modifier_pool_alloc_node()
{
    G2dNode *n = free;
    if (n == 0)
        return new G2dNode;
    free = n->next;
    n->next = 0;
    return n;
}
