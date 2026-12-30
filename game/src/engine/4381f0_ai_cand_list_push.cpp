#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/net/message_buffer.h"
int G2BA::ai_cand_list_push(int *r)
{
    if (cnt >= cap)
        return 0;
    G2BRec *d = (G2BRec *)data + cnt;
    *d = *(G2BRec *)r;
    cnt++;
    return 1;
}
