#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/net/message_buffer.h"

int *G2BA::ai_cand_list_take_next()
{
    if (f4c < cnt && f48 < 15) {
        int n = f4c;
        int *d = data + n * 4;
        ord[f48] = n;
        f4c++;
        f48++;
        return d;
    }
    return 0;
}
