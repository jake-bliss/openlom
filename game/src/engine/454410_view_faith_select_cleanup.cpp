#include "../../include/lom/unit.h"
#include "../../include/lom/types/res_mgr.h"
struct G2dCam {
    void f469d80(float) __asm__("__ZN5G3FLt21camera_set_rotation_xEf");
    void f469e80(float) __asm__("__ZN6G3FLtB21camera_set_rotation_zEf");
};
extern G2dCam g_5876d0;
extern ResMgr g_584ae8;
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
#include "../../include/lom/game/records/LocObs_2.h"
#include "../../include/lom/game/records/MapGuard.h"
#include "../../include/lom/game/records/Rec1k.h"
#include "../../include/lom/types/player.h"
#include "../../include/lom/types/game_state.h"
struct __attribute__((aligned(8))) G2dGame : GameState {
    void f481610(int) __asm__("__ZN10E2Gs48161013time_set_viewEi");
    int view_faith_select_cleanup();
};
int G2dGame::view_faith_select_cleanup()
{
    g_5876d0.f469d80(fbc);
    g_5876d0.f469e80(fc0);
    g_584ae8.game_set_mode_tick_time(2, 0x42);
    g_584ae8.game_set_mode_scale(8, 0.15f);
    f481610(2);
    return 1;
}
