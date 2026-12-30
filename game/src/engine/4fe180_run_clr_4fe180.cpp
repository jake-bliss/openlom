#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
struct G10Rn {
    char p[0x22ebc];
    char lom_gap_0[820]; int a;
    lom_iptr b;
    void f4fe020() __asm__("__ZN5G10Cl10clr_4fe020Ev");
    void run_clr_4fe180();
};
extern GameScript *game_script_vm;
void G10Rn::run_clr_4fe180()
{
    game_script_vm->exec_value(a, LOM_SVSTORED(b));
    f4fe020();
}
