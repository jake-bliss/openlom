#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6Tab::hotkey_table_get(G6Hk *out, int key)
{
    for (int i = 0; i < n; i++) {
        if (v[i].k == key) {
            *out = v[i];
            return 1;
        }
    }
    return 0;
}
