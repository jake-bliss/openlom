#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
void G1CRuns::path_pool_free()
{
    if (p != 0) {
        eng_dbg_free(p, eng_dbg_file, 0x3f6, 0);
        lom_cst(8, &(size),  (0));
    }
}
