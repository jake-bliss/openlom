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
#include "../../include/lom/types/map.h"
struct __attribute__((aligned(8))) G3CMapRows : Map {
    void f4562f0(int, int) __asm__("__ZN1S1fEii$2b5a6ee4");
    void city_battle_block_vertical_cells(int x, int y0, int y1);
};
void G3CMapRows::city_battle_block_vertical_cells(int x, int y0, int y1)
{
    if (y0 < 0)
        y0 = 0;
    if (y1 >= lw)
        y1 = lh - 1;
    for (; y0 <= y1; y0++)
        f4562f0(x, y0);
}
