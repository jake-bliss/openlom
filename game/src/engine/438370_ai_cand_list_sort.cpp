#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/net/message_buffer.h"
void G2BA::ai_cand_list_sort()
{
    eng_qsort(data, cnt, 0x10, (int (__cdecl *)(const void *, const void *))ai_cand_compare);
}
