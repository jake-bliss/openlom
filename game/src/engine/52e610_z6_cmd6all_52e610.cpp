#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#ifdef __LP64__
struct L52e610Cb {
    static void f4051f0(void *a, void *b) __asm__("__Z19army_command_subdueP6EntityS0_");
};
#endif
void G12Z6::f52e610(G12Un48 *a)
{
    if (a->f48 != f00) {
        int best = f52e580();
        if (best != -1) {
            int n;
            int *p;
            G12Un48 *u = (G12Un48 *)((G12Cb *)&g_5aa12c)->f482ac0(best, 0);
            if (u != 0 && u->f48 == f00)
#ifdef __LP64__
                ((L52e610Cb *)&g_5aa12c)->f4051f0(u, a);
#else
                ((G12Cb *)&g_5aa12c)->f4051f0((unsigned)u, a);
#endif
            n = 0x1e;
            p = (int *)((char *)this + 0x18);
            do {
                if (*p != best) {
                    u = (G12Un48 *)((G12Cb *)&g_5aa12c)->f482ac0(*p, 0);
                    if (u != 0 && u->f48 == f00 && a->f420620() == 0)
                        ((G12Cb *)&g_5aa12c)->f4076f0(u->f28, a->f28, a->f1c);
                }
                p += 3;
                n--;
            } while (n != 0);
        }
    }
}
