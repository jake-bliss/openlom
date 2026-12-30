#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/lp64.h"
int G8Arr::sprite_ref_palette_array_alloc(int n)
{
    sprite_ref_palette_array_free();
    if (n < 1)
        return 0;
    data = (lom_iptr *)eng_dbg_alloc(n * (int)sizeof(lom_iptr), eng_dbg_file, 0x3fa, 0);
    if (data == 0)
        return 0;
    cap = n;
    cnt = 0;
    return 1;
}
