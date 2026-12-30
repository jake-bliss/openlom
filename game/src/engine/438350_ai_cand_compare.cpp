#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/net/message_buffer.h"
int ai_cand_compare(int *a, int *b)
{
    int d = (LOM_UNSHIFTED("src/eng/438350_ai_cand_compare.cpp:5: []: object of unknown layout"), b[2]) - (LOM_UNSHIFTED("src/eng/438350_ai_cand_compare.cpp:5: []: object of unknown layout"), a[2]);
    if (d == 0)
        d = (LOM_UNSHIFTED("src/eng/438350_ai_cand_compare.cpp:7: []: object of unknown layout"), a[3]) - (LOM_UNSHIFTED("src/eng/438350_ai_cand_compare.cpp:7: []: object of unknown layout"), b[3]);
    return d;
}
