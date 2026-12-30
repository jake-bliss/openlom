#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/net/message_buffer.h"
int *G2BA::ai_cand_list_selected_get(int i)
{
    return (int *)((char *)data + ord[i] * 16);
}
