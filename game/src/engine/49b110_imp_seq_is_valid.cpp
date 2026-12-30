#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6Mp::imp_seq_is_valid(int idx)
{
    if (idx < 0 || idx >= n)
        return 0;
    if (map == 0)
        return 1;
    return map[idx] >= 0;
}
