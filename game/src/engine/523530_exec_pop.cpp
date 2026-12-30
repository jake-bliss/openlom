#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
extern GameScript *game_script_vm;
struct Self : Entity {
    lom_uptr army_helper_523530(int arg);
};
lom_uptr Self::army_helper_523530(int arg)
{
    if (PF(this, unsigned, 120) == 0)
        return 0;
    ScriptValue v = PF(this, ScriptValue, 120);
    if ((char)v.tag == 6 && (v.tag & 0x100) == 0)
        vm_push_tp(game_script_vm, 1, arg);
#ifdef __LP64__
    game_script_vm->exec_value_sv(v);
#else
    game_script_vm->exec_value(PF(this, unsigned, 0x3c), LOM_SVSTORED(PF(this, unsigned, 0x40)));
#endif
    VM_POP_INTO(game_script_vm, v);
    if ((v.tag & 0xff) == 0)
        return 0;
#ifdef __LP64__
    return (v.tag & 0xff) == 8 ? (lom_uptr)v.p : 0;
#else
    return *(volatile unsigned *)&v.u & (((v.tag & 0xff) != 8) - 1);
#endif
}
