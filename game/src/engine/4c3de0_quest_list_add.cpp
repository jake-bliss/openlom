#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
struct G8Qe {
    int a;
    char b;
    G8Qe(int x, char y) __asm__("__lom_thisret___ZN4G8Qb7f4c3bb0Eic");
    ~G8Qe() __asm__("__lom_thisret___Z7op_noopP10GameScript");
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct G8Ax {
    int cap;
    int cnt;
    G8Qe *data;
    void quest_list_push(int *s) __asm__("__ZN4G8Ar15quest_list_pushEPi");
    int quest_list_add(int x, char y);
};
int G8Ax::quest_list_add(int x, char y)
{
#ifdef __LP64__
    { volatile char yv = y; y = yv; }
#endif
    if (cnt >= cap)
        return 0;
    G8Qe *q = new G8Qe(x, y);
    int n = cnt;
    quest_list_push((int *)q);
    lom_delete(q);
    return n;
}
