#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct G11Ob {
    virtual int v0() = 0;
    virtual int v1() = 0;
    virtual int v2() = 0;
    virtual int v3() = 0;
    virtual int v4() = 0;
    virtual int v5() = 0;
    virtual int v6() = 0;
    virtual int v7() = 0;
    virtual int v8() = 0;
    virtual int v9() = 0;
    virtual int v10() = 0;
    virtual int v11() = 0;
    virtual int v12() = 0;
    virtual int v13() = 0;
    virtual int v14() = 0;
    virtual int v15() = 0;
    char pad[0x28 - 4];
    char lom_gap_0[36]; int w28;
};
extern GameState g_5aa12c;
extern int g_573be4;
struct __attribute__((aligned(8))) G11N {
    char pad[0x68];
    char lom_gap_0[60]; int cur;
    G11Ob *f51bd20(void *) __asm__("__lom_abi_2d401e6f92");
    void f51c4c0(G11Ob *) __asm__("__ZN4G11N11post_51c4c0EP5G11Ob");
    void f51c6b0() __asm__("__ZN4G11C16ai_advance_phaseEv");
    void sel_51c540();
};
void G11N::sel_51c540()
{
    int k = g_573be4;
    G11Ob *p;
    if (k < 0)
        p = f51bd20(0);
    else
        p = f51bd20(g_5aa12c.find_3(k, 3));
    while (p) {
        if (p->v15() == cur) {
            g_573be4 = lom_cld(8, &(p->w28));
            f51c4c0(p);
            return;
        }
        p = f51bd20(p);
    }
    g_573be4 = -1;
    f51c6b0();
}
