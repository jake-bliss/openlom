#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
struct G5UnS3 : GameScript {
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void f4d05e0(unsigned a, int *b);
};
extern G5UnS3 *game_script_vm;
#ifdef __LP64__
struct G5Prog6 { ScriptValue sv; void progress_bar_report_to_script(int v); };
#else
struct G5Prog6 { unsigned a; int *b; void progress_bar_report_to_script(int v); };
#endif
void G5Prog6::progress_bar_report_to_script(int v)
{
    G5UnS3 *u = game_script_vm;
    if (*(char *)this != 0) {
#ifdef __LP64__
        if (u->sp != 0) {
            VM_PUSH_LOCALVAL((VmQ *)u, 1, v);
        } else {
#else
        if (u->sp != 0) {
            int k = game_script_vm->sp - 1;
            game_script_vm->sp = k;
            int base = u->f50;
            *(int *)(base + k * 8) = 1;
            *(int *)(base + 4 + k * 8) = v;
        } else {
#endif
            game_script_vm->error_code = 3;
            u->f4d4550();
            u->error_code = 0;
            u->error_aux = 0;
        }
#ifdef __LP64__
        ((VmQ *)game_script_vm)->exec_value(sv.tag, LOM_SVV(sv));
#else
        game_script_vm->f4d05e0(a, b);
#endif
    }
}
