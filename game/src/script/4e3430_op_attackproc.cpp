#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_attackproc(GameScript *vm)
{
    script_attack_proc = vm->pop_inline();
}
