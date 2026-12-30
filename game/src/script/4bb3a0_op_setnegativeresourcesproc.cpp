#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_setnegativeresourcesproc(GameScript *vm)
{
    negative_resources_proc = vm->pop_inline();
}
