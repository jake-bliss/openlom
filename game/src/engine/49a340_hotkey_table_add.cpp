#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6Tab::hotkey_table_add(G6Hk *key)
{
    int found = -1;
    int empty = -1;
    if (v == 0)
        return -1;
    G6Hk *e = v;
    for (int i = 0; i < n; i++, e++) {
        if (e->k == key->k)
            found = i;
        if (e->k == -1)
            empty = i;
    }
    int idx;
    if (found > -1)
        idx = found;
    else if (empty > -1)
        idx = empty;
    else
        idx = cur;
    if (idx >= n)
        return -1;
    v[idx] = *key;
    cur++;
    return idx;
}
