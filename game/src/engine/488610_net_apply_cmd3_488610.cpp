#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
struct G5UnS6 { void f4d09a0(unsigned a, int *b, int c) __asm__("__ZN10GameScript12exec_checkedEj9lom_svpayi"); };
extern G5UnS6 *game_script_vm;
struct G5GsAL : GameState { int net_apply_cmd3_488610(); };
int G5GsAL::net_apply_cmd3_488610()
{
    if (*((char *)this + (29392)) != 0) {
        game_script_vm->f4d09a0(*(unsigned *)((char *)this + (29392)), *(int **)((char *)this + (29400)), 0);
        return 1;
    }
    return 0;
}
