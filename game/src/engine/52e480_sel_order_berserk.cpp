#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#ifdef __LP64__
struct L52e480Cb {
    static void f4050e0(void *a, void *b) __asm__("__Z20army_command_berserkP6EntityS0_");
};
#endif
void G12Z6::sel_order_berserk(G12Un48 *a)
{
    if (a->f48 != f00) {
        int n = 0x1e;
        int *p = (int *)((char *)this + 0x18);
        do {
            G12Un48 *u = (G12Un48 *)((G12Cb *)&g_5aa12c)->f482ac0(*p, 0);
            G12Ab *t;
            if (u != 0 && u->f48 == f00 && a->f420620() == 0)
#ifdef __LP64__
                ((L52e480Cb *)&g_5aa12c)->f4050e0(u, a);
#else
                ((G12Cb *)&g_5aa12c)->f4050e0((unsigned)u, a);
#endif
            t = f52be20();
            if (t != 0)
                t->f41ed80(0x19);
            p += 3;
            n--;
        } while (n != 0);
    }
}
