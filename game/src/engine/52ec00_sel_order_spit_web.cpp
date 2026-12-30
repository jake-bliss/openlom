#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
struct L52ec00Cb {
    static void f409c50(void *a, void *b) __asm__("__Z21army_command_spit_webP6G1BEntS0_");
};
#endif
#ifdef __LP64__
#define PI lom_iptr
#else
#define PI int
#endif
void G12Z6::sel_order_spit_web(PI v)
{
    int cnt = sel_count_own_armies();
    if (cnt > 0) {
        int n = 0x1e;
        int *p = (int *)((char *)this + 0x18);
        do {
            G12Un48 *u = (G12Un48 *)((G12Cb *)&g_5aa12c)->f482ac0(*p, 0);
            if (u != 0 && u->f48 == f00) {
                if (((G12Sl *)((char *)u + (384)))->unit_can_spit_web() != 0)
#ifdef __LP64__
                    ((L52ec00Cb *)&g_5aa12c)->f409c50(u, (void *)v);
#else
                    ((G12Cb *)&g_5aa12c)->f409c50((unsigned)u, v);
#endif
            }
            p += 3;
            n--;
        } while (n != 0);
    }
}
