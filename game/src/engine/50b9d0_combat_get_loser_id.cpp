#include "../../include/lom/unit.h"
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
struct __attribute__((aligned(8))) G11Pk2 : GameState {
    int f50b9a0() __asm__("__ZN5G11Pk20combat_get_winner_idEv");
    int combat_get_loser_id();
};
int G11Pk2::combat_get_loser_id()
{
    int r = f50b9a0();
    if (r >= 0) {
        if (r == f6a8)
            return fc84;
        return f6a8;
    }
    return r;
}
