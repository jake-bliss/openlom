#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
extern GameScript *game_script_vm;
struct Self : Entity {
    lom_uptr cls4_helper_4f0fa0(int arg);
};
lom_uptr Self::cls4_helper_4f0fa0(int arg)
{
    int net = 1;
    if (PF(this, unsigned, 232) == 0)
        return 0;
    ScriptValue v = PF(this, ScriptValue, 232);
    if ((char)v.tag == 6 && (v.tag & 0x100) == 0)
        {
        vm_push_tp(game_script_vm, 1, arg);
        net = 0;
    }
    game_script_vm->exec_checked(PF(this, unsigned, 232), LOM_SVSTORED(PF(this, unsigned, 240)), net);
    VM_POP_INTO(game_script_vm, v);
    if ((v.tag & 0xff) == 0)
        return 0;
#ifdef __LP64__
    return (v.tag & 0xff) == 8 ? (lom_uptr)v.p : 0;
#else
    return *(volatile unsigned *)&v.u & (((v.tag & 0xff) != 8) - 1);
#endif
}
