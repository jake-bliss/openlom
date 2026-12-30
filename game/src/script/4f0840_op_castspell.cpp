#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h_c.h"
void __cdecl op_castspell(GameScript *vm)
{
    ((OhcRes *)&g_res)->f4f07c0(spell_cast_data);
}
