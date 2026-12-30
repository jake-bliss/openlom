#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
static inline lom_svpay g11_pay(const lom_tv &t)
{
    lom_svpay p;
    p.v = (unsigned long)t.v;
    return p;
}
#endif
extern GameScript *game_script_vm;
struct G11N2 {
    int f51d200(int *, int) __asm__("__ZN4D2Ec14ev_call_51d200EP4D2Svi");
    void f51c6b0() __asm__("__ZN4G11C16ai_advance_phaseEv");
    void post_51c1e0();
};
void G11N2::post_51c1e0()
{
#ifdef __LP64__
    lom_tv b;
#define G11B ((int *)&b)
#define G11T (b.tag)
#define G11P g11_pay(b)
#else
    int b[2];
#define G11B b
#define G11T (b[0])
#define G11P LOM_SVI32(b[1])
#endif
    if (f51d200(G11B, 3))
        game_script_vm->exec_checked(G11T, G11P, 0);
    f51c6b0();
}
