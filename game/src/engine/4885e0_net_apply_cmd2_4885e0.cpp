#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
struct G5UnS5 { void f4d09a0(unsigned a, int *b, int c) __asm__("__ZN10GameScript12exec_checkedEj9lom_svpayi"); };
extern G5UnS5 *game_script_vm;
struct G5GsAK : GameState { int net_apply_cmd2_4885e0(); };
int G5GsAK::net_apply_cmd2_4885e0()
{
    if (*((char *)this + (29360)) != 0) {
        game_script_vm->f4d09a0(*(unsigned *)((char *)this + (29360)), *(int **)((char *)this + (29368)), 0);
        return 1;
    }
    return 0;
}
