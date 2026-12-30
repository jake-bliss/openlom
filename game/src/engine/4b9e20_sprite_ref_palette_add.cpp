#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/lp64.h"
int G8Arr::sprite_ref_palette_add(const char *name)
{
    char buf[0x300];
    if (cnt >= cap)
        return -1;
    if (f4a2380(name, buf) == 0)
        return -1;
    int i = 0;
    do {
        buf[i] = buf[i] << 2;
        i++;
    } while (i < 0x300);
    data[cnt] = LOM_P2I(((G6Gs *)&g_res)->gfx_find_or_add_palette((unsigned char *)buf, (void *)name));
    return ++cnt - 1;
}
