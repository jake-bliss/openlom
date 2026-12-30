#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
extern GameScript *game_script_vm;
#include "../../include/lom/game/records/G7S12.h"
struct Self : G7S12 {
    lom_uptr tsprite_tu_50ce50(int arg);
};
lom_uptr Self::tsprite_tu_50ce50(int arg)
{
    if (PF(this, unsigned, 40) == 0)
        return 0;
    ScriptValue v = PF(this, ScriptValue, 40);
    if ((char)v.tag == 6 && (v.tag & 0x100) == 0)
        vm_push_tp(game_script_vm, 1, arg);
    game_script_vm->exec_value(PF(this, unsigned, 40), LOM_SVSTORED(PF(this, unsigned, 48)));
    VM_POP_INTO(game_script_vm, v);
    if ((v.tag & 0xff) == 0)
        return 0;
#ifdef __LP64__
    return (v.tag & 0xff) == 8 ? (lom_uptr)v.p : 0;
#else
    return *(volatile unsigned *)&v.u & (((v.tag & 0xff) != 8) - 1);
#endif
}
