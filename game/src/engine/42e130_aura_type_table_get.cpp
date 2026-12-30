#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
#include "../../include/lom/lp64.h"
G1DDef *G1DReg::aura_type_table_get(int i)
{
    if (i >= 0 && i < cnt && arr != 0)
        return LOM_I2P(G1DDef *, LOM_P2I(arr) + ( ( lom_ix ( i * 0x48)- 0 ) / 72 * 104 + 0 ) ) ;
    return 0;
}
