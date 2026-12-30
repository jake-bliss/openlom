#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/game/records/EntityClass.h"
#include "../../include/lom/types/entity.h"
#include "../../include/lom/types/aux_base.h"
#include "../../include/lom/types/entity_table.h"
#include "../../include/lom/types/cell.h"
#include "../../include/lom/types/loc.h"
#include "../../include/lom/game/records/TileDefs.h"
#include "../../include/lom/types/map.h"
#include "../../include/lom/types/res_mgr.h"
#include "../../include/lom/game/records/LocObs_2.h"
#include "../../include/lom/game/records/MapGuard.h"
#include "../../include/lom/game/records/Rec1k.h"
#include "../../include/lom/types/player.h"
#include "../../include/lom/types/game_state.h"
struct __attribute__((aligned(8))) G2rU : GameState {
    unsigned f449a20(lom_iptr a) __asm__("__ZN1S1fEl");
    int army_can_benefit_from_building(lom_iptr a);
};
int G2rU::army_can_benefit_from_building(lom_iptr a)
{
    if (a != 0) {
        unsigned s = f449a20(a);
        switch (field_56) {
        case 0:
            return s != 2;
        case 1:
            return (s == 0 || s == 3) ? 1 : 0;
        case 2:
            if (s != 1 && s != 3 && s != 6)
                return 1;
            break;
        case 3:
            if (s != 1 && s != 4)
                return 1;
            break;
        case 4:
            if (s != 2 && s != 4)
                return 1;
            break;
        case 5:
            return s != 1;
        case 6:
        case 7:
            return 1;
        }
    }
    return 0;
}
