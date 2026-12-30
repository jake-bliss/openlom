#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_setdungeonarmyinstantiateproc(GameScript *vm)
{
    dungeon_army_instantiate_proc = vm->pop_inline();
}
