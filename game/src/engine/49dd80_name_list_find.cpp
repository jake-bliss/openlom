#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int __cdecl f547b90(const char *, const char *);
int G6Ls::name_list_find(const char *s)
{
    for (int i = 0; i < n; i++) {
        if (f547b90(v[i], s) == 0)
            return i;
    }
    return -1;
}
