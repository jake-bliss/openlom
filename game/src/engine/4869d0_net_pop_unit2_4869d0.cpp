#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
struct G5UnS2 : GameScript {
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void f4d05e0(unsigned a, int *b) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
    void push(int kind, int v)
    {
#ifdef __LP64__
        if (sp != 0) {
            VM_PUSH_LOCALVAL((VmQ *)this, kind, v);
        } else {
#else
        if (sp != 0) {
            int k = sp - 1;
            sp = k;
            int base = (long)stack;
            *(int *)(base + k * 8) = kind;
            *(int *)(base + 4 + k * 8) = v;
        } else {
#endif
            error_code = 3;
            f4d4550();
            error_code = 0;
            error_aux = 0;
        }
    }
};
extern G5UnS2 *game_script_vm;
struct G5GsAE : GameState { void net_pop_unit2_4869d0(int v); };
void G5GsAE::net_pop_unit2_4869d0(int v)
{
    if (*((char *)this + (168832)) != 0) {
        G5UnS2 *u = game_script_vm;
        u->push(1, v);
        game_script_vm->f4d05e0(*(unsigned *)((char *)this + (168832)), *(int **)((char *)this + (168840)));
    }
}
