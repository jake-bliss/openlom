#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
void G8Arr::sprite_ref_palette_array_free()
{
    if (data != 0) {
        f53385e(data, eng_dbg_file, 0x3f6, 0);
        data = 0;
        cap = 0;
        cnt = 0;
    }
}
