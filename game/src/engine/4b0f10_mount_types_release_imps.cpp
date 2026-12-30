#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#ifdef __LP64__
#define G7_STRIDE (int)sizeof(G7S12)
#else
#define G7_STRIDE 0x30
#endif
void G7Ar::mount_types_release_imps()
{
    int i = 0;
    if (0 < n) {
        int off = 0;
        do {
            G7E30 *e = (G7E30 *)(off + base);
            e->mount_type_release_imps();
            i++;
            off += G7_STRIDE;
        } while (i < n);
    }
}
