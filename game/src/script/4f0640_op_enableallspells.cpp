#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h_c.h"
void __cdecl op_enableallspells(GameScript *vm)
{
    for (int i = 0; i < spell_count; i++) {
        int *e = ((OhcSpTab *)spell_table)->f4efe80(i);
        if (e)
            *e &= ~4;
    }
}
