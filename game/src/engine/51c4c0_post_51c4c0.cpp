#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
extern GameScript *game_script_vm;
struct __attribute__((aligned(8))) G11Ob {
    char pad[0x28];
    char lom_gap_0[40]; int w28;
};
#ifdef __LP64__
static inline lom_svpay g11_pay(const lom_tv &t)
{
    lom_svpay p;
    p.v = (unsigned long)t.v;
    return p;
}
#endif
struct G11N {
    int f51d200(int *, int) __asm__("__ZN4D2Ec14ev_call_51d200EP4D2Svi");
    void post_51c4c0(G11Ob *o);
};
void G11N::post_51c4c0(G11Ob *o)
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
    if (f51d200(G11B, 0xf)) {
        ScriptValue t;
        t.tag = 1;
        t.i = lom_cld(8, &(o->w28));
        GameScript *vm = game_script_vm;
        int c = vm->sp;
        if (c) {
            c--;
            vm->sp = c;
            ScriptValue *s = vm->stack;
            s[c] = t;
        } else {
            vm->error_code = 3;
            vm->script_report_current_error();
            vm->error_code = 0;
            vm->error_aux = 0;
        }
        game_script_vm->exec_checked(G11T, G11P, -1);
    }
}
