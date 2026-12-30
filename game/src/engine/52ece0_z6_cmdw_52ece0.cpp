#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#ifdef __LP64__
struct L52ece0Cb {
    void f404f30(void *a, int v) __asm__("__ZN1S1fEP1Os");
};
#endif
void G12Z6::f52ece0(int v)
{
    int cnt = sel_count_own_armies();
    if (cnt > 0) {
        int n = 0x1e;
        int *p = (int *)((char *)this + 0x18);
        do {
            G12Un48 *u = (G12Un48 *)((G12Cb *)&g_5aa12c)->f482ac0(*p, 0);
            if (u != 0 && u->f48 == f00)
#ifdef __LP64__
                ((L52ece0Cb *)&g_5aa12c)->f404f30(u, v);
#else
                ((G12Cb *)&g_5aa12c)->f404f30((unsigned)u, v);
#endif
            p += 3;
            n--;
        } while (n != 0);
    }
}
