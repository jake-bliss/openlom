#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
int G1CRuns::path_pool_alloc(int n)
{
    path_pool_free();
    p = (unsigned char *)(LOM_UNSHIFTED("src/eng/427760_path_pool_alloc.cpp:5: al: allocation of unknown size"), eng_dbg_alloc(n, eng_dbg_file, 0x3fa, 0));
    if (p == 0)
        return 0;
    lom_cst(8, &(size),  (n));
    for (int i = 0; i < n; i++)
        *(i + p) = 0x10;
    return 1;
}
