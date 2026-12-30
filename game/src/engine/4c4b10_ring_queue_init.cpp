#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
#include "../../include/lom/direct.h"
extern const char ring_queue_msg_init_invalid_params[];
int G8Bm::ring_queue_init(int w, int h)
{
    ring_queue_free();
    if (w >= 1 && h >= 1) {
        a10 = (char *)eng_dbg_alloc(h * w, eng_dbg_file, 0x3fa, 0);
        a0 = 0;
        a4 = 0;
        lom_cst(8, &(a8),  (w));
        ac = h;
        a14 = (char *)eng_dbg_alloc(h, eng_dbg_file, 0x3fa, 0);
        if (a10 != 0 && a14 != 0)
            return 1;
        ring_queue_free();
        return 0;
    }
    OutputDebugStringA(ring_queue_msg_init_invalid_params);
    return 0;
}
