#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
struct __attribute__((aligned(8))) R4f0c20 {
    char p[0x5c];
    char lom_gap_0[60]; int a;
    char lom_gap_1[4]; int b;
};
struct T4f0c20 {
    R4f0c20 *f4efe80(int) __asm__("__ZN1T12cls4_get_recEi");
};
extern int g_584c94;
extern T4f0c20 spell_table;
extern GameScript *game_script_vm;
struct C4f0c20 {
    int spell_effect_tick();
};
int C4f0c20::spell_effect_tick()
{LOM_UNSHIFTED("src/eng/4f0c20_spell_effect_tick.cpp: view parted flow: A:__ZN7C4f0c2017spell_effect_tickEv:t + 0x0 as T:T47cb00@src/eng/47cb00_cls7_tu_47cb00.cpp");
    g_584c94 = ( lom_cld ( 8 , & PF(this, int, 80 ) ));
    R4f0c20 *r = spell_table.f4efe80(PF(this, int, 136));
    if (r)
        game_script_vm->exec_checked(r->a, LOM_SVSTORED(r->b), 0);
    if (--PF(this, int, 172) < 1)
        g_state.fn_483be0((Entity *)this);
    return 1;
}
