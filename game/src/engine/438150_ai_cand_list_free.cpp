#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/net/message_buffer.h"
void G2BA::ai_cand_list_free()
{
    if (data != 0) {
        eng_dbg_free(data, eng_dbg_file, 0x3f6, 0);
        data = 0;
        cnt = 0;
        cap = 0;
        f48 = 0;
        f4c = 0;
    }
}
