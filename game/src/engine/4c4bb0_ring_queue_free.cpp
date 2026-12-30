#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
void G9Rb::ring_queue_free()
{
    if (p != 0) {
        f53385e(p, eng_dbg_file, 0x3f6, 0);
        p = 0;
    }
    if (q != 0) {
        f53385e(q, eng_dbg_file, 0x3f6, 0);
        q = 0;
    }
    b = 0;
    a = 0;
}
