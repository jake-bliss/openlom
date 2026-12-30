#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern int city_mod_memory_bytes;
struct G2dGuard { unsigned char a : 1; };
extern G2dGuard g_5792b8;
struct G2dMod {
    char p[0x24];
    G2dMod *next;
    ~G2dMod() { city_mod_memory_bytes -= 0x28; }
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct G2dModPool {
    G2dMod *head;
    G2dModPool() { head = 0; }
    ~G2dModPool()
    {
        if (!g_5792b8.a) {
            g_5792b8.a = 1;
            while (head) {
                G2dMod *n = head;
                head = head->next;
                lom_delete(n);
            }
        }
    }
};
G2dModPool city_mod_pool;
