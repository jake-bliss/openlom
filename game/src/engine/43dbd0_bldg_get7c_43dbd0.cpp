#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/bldg_unit.h"
struct Self : BldgUnit {
    Entity *bldg_get7c_43dbd0();
};
Entity *Self::bldg_get7c_43dbd0()
{LOM_UNSHIFTED("src/eng/4c6ad0_region_map_auto_assign_regions.cpp: view parted flow: T:A6@src/eng/41a7d0_army_vslot6_41a7d0.cpp + 0x0 as A:__ZN4Self17bldg_get7c_43dbd0Ev:t"); LOM_UNSHIFTED("src/vm/444990_op_buildingmaxlevel.cpp: view parted flow: T:E1Sv@src/eng/453ad0_load_state_453ad0.cpp + 0x0 as A:__ZN4Self17bldg_get7c_43dbd0Ev:t");
    int v = f7c;
    if (v == -1)
        return 0;
    return g_state.find(v, 3);
}
