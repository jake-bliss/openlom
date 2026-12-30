#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#ifdef __LP64__
struct L52e6d0Cb {
    static void f405130(void *a, void *b) __asm__("__Z25army_command_aimed_attackP6EntityS0_");
    static void f404ee0(void *a, void *b) __asm__("__Z20army_cmd_join_404ee0P6EntityS0_");
};
#endif
struct __attribute__((aligned(8))) D2U7 : G12Un48 {
    int f4205e0() __asm__("__ZN6ArmySl27army_current_unit_is_rangedEv");
};
struct D2Z7 : G12Z6 {
    void sq_rotate(G12Un48 *u);
};
void D2Z7::sq_rotate(G12Un48 *u)
{
    int ids[30];
    int cnt;
    int *p;
    int *q;
    int n;
    int i;
    int k;
    G12Un48 *w;
    if (u->f48 != f00) {
        cnt = 0;
        p = ids;
        n = 0x1e;
        q = &f18[0];
        do {
            w = (G12Un48 *)((G12Cb *)&g_5aa12c)->f482ac0(*q, 0);
            if (w != 0 && w->f48 == f00) {
                if (u->f420620() == 0) {
                    if (((D2U7 *)w)->f4205e0() != 0) {
#ifdef __LP64__
                        ((L52e6d0Cb *)&g_5aa12c)->f405130(w, u);
#else
                        ((G12Cb *)&g_5aa12c)->f405130((unsigned)w, u);
#endif
                        *p = lom_cld(8, &(w->f28));
                        cnt++;
                        p++;
                    }
                }
            }
            q += 3;
            n--;
        } while (n != 0);
        if (cnt >= 1) {
            i = 0;
            k = 0x1e;
            q = &f18[0];
            do {
                w = (G12Un48 *)((G12Cb *)&g_5aa12c)->f482ac0(*q, 0);
                if (w != 0 && w->f48 == f00) {
                    if (u->f420620() == 0) {
                        if (((D2U7 *)w)->f4205e0() == 0) {
                            u = (G12Un48 *)((G12Cb *)&g_5aa12c)->f482ac0(ids[i], 0);
                            if (u != 0 && u->f48 == f00)
#ifdef __LP64__
                                ((L52e6d0Cb *)&g_5aa12c)->f404ee0(w, u);
#else
                                ((G12Cb *)&g_5aa12c)->f404ee0((unsigned)w, (unsigned)u);
#endif
                            i++;
                            if (i >= cnt)
                                i = 0;
                        }
                    }
                }
                q += 3;
                k--;
            } while (k != 0);
        }
    }
}
