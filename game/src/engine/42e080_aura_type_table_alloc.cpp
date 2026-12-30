#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts_spell.h"
int G1DReg::aura_type_table_alloc(int n)
{
    int r;
    if (n < 1) {
        r = 0;
    } else {
        f4b0e00();
        arr = new G1DSp[n];
        r = 0;
        if (arr != 0) {
            cap = n;
            cnt = 0;
            r = 1;
        }
    }
    return r;
}
