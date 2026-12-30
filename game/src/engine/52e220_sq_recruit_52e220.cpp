#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#ifdef __LP64__
struct L52e220Cb {
    static void f404f90(void *a, void *b) __asm__("__Z19army_command_attackP6EntityS0_");
};
#endif
struct __attribute__((aligned(8))) D2U6 : G12Un48 {
    int f458170() __asm__("__Z16gate_state_not_7v");
};
struct D2Z6 : G12Z6 {
    void sq_recruit(G12Un48 *u);
};
void D2Z6::sq_recruit(G12Un48 *u)
{
    int ok;
    int i;
    int *p;
    volatile int pad[8];
    pad[0] = 0;
    pad[1] = 0;
    pad[2] = 0;
    if (u->f48 == f00) {
        if ((~u->f30 & 0x100) != 0)
            ((G12Bt *)this)->f52b6f0(u->f28, 0x100);
    } else if (sel_count_own_armies() > 0) {
        ok = 1;
        if (u->f420620() != 0 && ((D2U6 *)u)->f458170() != 0)
            ok = 0;
        if (ok) {
            p = &f18[0];
            for (i = 0x1e; i != 0; i--) {
                G12Un48 *w = (G12Un48 *)((G12Cb *)&g_5aa12c)->f482ac0(*p, 0);
                if (w != 0 && w->f48 == f00) {
                    if (w->f420620() == 0) {
#ifdef __LP64__
                        ((L52e220Cb *)&g_5aa12c)->f404f90(w, u);
#else
                        ((G12Cb *)&g_5aa12c)->f404f90((unsigned)w, u);
#endif
                        G12Ab *a = f52be20();
                        if (a != 0)
                            a->f41ed80(0x19);
                    }
                }
                p += 3;
            }
        }
    }
}
