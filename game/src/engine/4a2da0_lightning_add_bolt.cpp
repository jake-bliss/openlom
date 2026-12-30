extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/stride.h"
int G7Sl::lightning_add_bolt(G7El *src)
{
    int found = 0;
    int cnt = n0;
    if (n4 >= cnt)
        return -1;
    G7El *base = LOM_I2P(G7El *, p18);
    if (base == 0)
        return -1;
    int i = 0;
    G7El *e;
    if (0 < cnt) {
        e = base;
        for (;;) {
            if ((e->w0 & 2) == 0) {
                found = 1;
                break;
            }
            i++;
#ifdef __LP64__
            e = (G7El *)((char *)e + LOM_BOLT_BYTES);
#else
            e = (G7El *)((char *)e + 0x58);
#endif
            if (i >= cnt)
                break;
        }
    }
    if (!found)
        return -1;
    *LOM_I2P(G7El *, ( ( lom_ix ( i * 0x58 ) - 0 ) / 88 * 96 + 0 ) + LOM_P2I(base)) = *src;
    (LOM_I2P(G7El *, p18 + ( ( lom_ix ( i * 0x58) - 0 ) / 88 * 96 + 0 ) ))->f4a2d80(1);
    n4++;
    return i;
}
