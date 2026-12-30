#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern GameScript *game_script_vm;
struct VM2 {
    void run(unsigned, int *, int) __asm__("__ZN10GameScript12exec_checkedEj9lom_svpayi");
};
struct Self : Entity {
    void cls7_helper_4f1710(char *a, int z);
};
void Self::cls7_helper_4f1710(char *a, int z)
{
    if (PF(this, char, 216) == 0)
        return;
    { GameScript *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, PF(a, int, 164)); }
    { GameScript *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, PF(a, int, 156)); }
    { GameScript *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, PF(a, int, 160)); }
    { GameScript *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, PF(a, int, 136)); }
    { GameScript *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, PF(a, int, 144)); }
    ((VM2 *)game_script_vm)->run(PF(this, unsigned, 216), PF(this, int *, 224), -5);
}
