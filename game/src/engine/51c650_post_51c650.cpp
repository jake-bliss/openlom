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
#ifdef __LP64__
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
#endif
extern GameScript *game_script_vm;
extern GameState g_5aa12c;
struct __attribute__((aligned(8))) G11N {
    char pad[0x68];
    char lom_gap_0[60]; int cur;
    int f51d200(int *, int) __asm__("__ZN4D2Ec14ev_call_51d200EP4D2Svi");
    void f51c6b0() __asm__("__ZN4G11C16ai_advance_phaseEv");
    void post_51c650();
};
void G11N::post_51c650()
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
    int lom_ck = g_5aa12c.chk_51ba70();
#ifdef __LP64__
    lom_dbg_tn("Zpost", lom_ck, cur, 0, 0);
#endif
    if (lom_ck) {
        int lom_ev = f51d200(G11B, 0x11);
#ifdef __LP64__
        lom_dbg_tn("Zpost2", lom_ev, 0, 0, 0);
#endif
        if (lom_ev)
            game_script_vm->exec_checked(G11T, G11P, 0);
        g_5aa12c.player_mark_end_turn_pending(cur);
        f51c6b0();
    }
}
