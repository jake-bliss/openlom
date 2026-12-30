#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
extern GameScript *game_script_vm;
extern int generic_event_proc, g_5a7d88;
int __stdcall art_vm_query_429620(int *p)
{
    if (generic_event_proc != 0) {
        GameScript *vm = game_script_vm;
        int a0 = p[0];
        VM_PUSH_LOCALVAL(vm, 1, a0);
        vm = game_script_vm;
        int a1 = (LOM_UNSHIFTED("src/eng/429620_art_vm_query_429620.cpp:15: []: object of unknown layout"), p[1]);
        VM_PUSH_LOCALVAL(vm, 1, a1);
        vm = game_script_vm;
        VM_PUSH_LOCALVAL(vm, 1, 9);
        game_script_vm->exec_checked(generic_event_proc, LOM_GPAY(g_5a7d88), -2);
        vm = game_script_vm;
        ScriptValue v = vm->pop_inline();
        switch (v.tag & 0xff) {
        case 1:
        case 2:
        case 4:
            break;
        default:
            vm->throw_error(0xe);
        }
    }
    return 1;
}
