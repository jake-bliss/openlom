#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/net/message_buffer.h"
G2BA::~G2BA()
{
    ai_cand_list_free();
}
