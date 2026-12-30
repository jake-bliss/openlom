#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
struct Self : Entity {
    int building_split_stationed_army(int a);
};
int Self::building_split_stationed_army(int a)
{LOM_UNSHIFTED("src/vm/43f560_op_exitbuilding.cpp: view parted flow: T:E1Sv@src/eng/453ad0_load_state_453ad0.cpp + 0x0 as A:__ZN4Self29building_split_stationed_armyEi:t");
    return stationed_army()->army_split_by_mask(a);
}
