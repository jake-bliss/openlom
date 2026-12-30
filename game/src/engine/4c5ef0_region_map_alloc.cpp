#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/direct.h"
extern "C" void *memset(void *, int, unsigned);
#pragma intrinsic(memset)
int G9Tm::region_map_alloc(int w, int h)
{
    EnterCriticalSection(cs);
    int r = 1;
    region_map_free();
    int n = h * w;
    a0 = (char *)eng_dbg_alloc(n * 6, eng_dbg_file, 0x3fa, 0);
    if (a0 == 0) {
        r = 0;
    } else {
        a4 = w;
        a8 = h;
        ac = n;
        memset(a0, 0, n * 6);
        f1b8 = 0;
    }
    LeaveCriticalSection(cs);
    return r;
}
