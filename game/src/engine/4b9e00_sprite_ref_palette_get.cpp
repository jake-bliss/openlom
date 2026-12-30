#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/lp64.h"
lom_iptr G8Arr::sprite_ref_palette_get(int i)
{
    if (i >= 0 && i < cnt)
        return data[i];
    return 0;
}
