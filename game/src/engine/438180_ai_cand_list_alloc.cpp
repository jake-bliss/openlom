#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/net/message_buffer.h"
int G2BA::ai_cand_list_alloc(int n)
{
    if (n < 1)
        return 0;
    cap = n;
    cnt = 0;
    data = (int *)eng_dbg_alloc(n << 4, eng_dbg_file, 0x3fa, 0);
    if (data == 0) {
        cap = 0;
        return 0;
    }
    return 1;
}
