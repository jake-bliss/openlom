#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern int city_mod_memory_bytes;
struct G2dMod {
    int p[9];
    G2dMod *next;
    G2dMod()
    {
        next = 0;
        city_mod_memory_bytes += 0x28;
    }
    void city_mod_node_release();
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
};
struct G2dModPool {
    G2dMod *head;
    G2dMod *city_mod_pool_alloc();
};
void G2dMod::city_mod_node_release() { city_mod_memory_bytes -= 0x28; }
G2dMod *G2dModPool::city_mod_pool_alloc()
{
    G2dMod *n = head;
    if (n == 0)
        return new G2dMod;
    head = n->next;
    n->next = 0;
    return n;
}
