#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
void __cdecl art_pool_static_dtor(void)
{
    if (g_578800 & 1)
        return;
    g_578800 |= 1;
    while (g_578818 != 0) {
        G1CNodeT *n = g_578818;
        g_578818 = g_578818->next;
        if (n != 0) {
            g_5788c8 -= 0x18;
            eng_dbg_free(n, eng_dbg_file, 0x3eb, 0);
        }
    }
}
