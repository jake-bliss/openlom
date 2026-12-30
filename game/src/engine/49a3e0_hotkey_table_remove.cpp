#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
void G6Tab::hotkey_table_remove(int key)
{
    for (int i = 0; i < n; i++)
        if (v[i].k == key)
            v[i].k = -1;
}
