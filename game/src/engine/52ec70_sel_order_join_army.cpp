#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
struct L52ec70Cb {
    void f4051c0(void *a) __asm__("__ZN1S1fEP1O");
    static void f404ee0(void *a, void *b) __asm__("__Z20army_cmd_join_404ee0P6EntityS0_");
};
struct L52ec70 : G12Z6 {
    void sel_order_join_army(void *v);
};
#endif
#ifdef __LP64__
void L52ec70::sel_order_join_army(void *v)
#else
void G12Z6::sel_order_join_army(unsigned v)
#endif
{
    int i;
    if (sel_count_own_armies() > 0) {
        for (i = 0; i < 0x1e; i++) {
            G12Un48 *u = (G12Un48 *)((G12Cb *)&g_5aa12c)->f482ac0(*(int *)((char *)this + 0x18 + i * 12), 0);
            if (u != 0 && u->f48 == f00) {
#ifdef __LP64__
                if ((void *)u == v)
                    ((L52ec70Cb *)&g_5aa12c)->f4051c0(u);
#else
                if ((unsigned)u == v)
                    ((G12Cb *)&g_5aa12c)->f4051c0((unsigned)u);
#endif
                else
#ifdef __LP64__
                    ((L52ec70Cb *)&g_5aa12c)->f404ee0(u, v);
#else
                    ((G12Cb *)&g_5aa12c)->f404ee0((unsigned)u, v);
#endif
            }
        }
    }
}
