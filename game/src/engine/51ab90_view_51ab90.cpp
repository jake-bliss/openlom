#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct G11Rc {
    int a, b, c, d;
};
struct G11Gb { void dirty_region_add_rect(G11Rc) __asm__("__ZN7G4CClip21dirty_region_add_rectE5G4CRc"); };
extern EntityTable map_entity_table;
extern G11Gb g_5a7aa4;
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/view_cam.h"
struct __attribute__((aligned(8))) G11Vw : ViewCam {
    void view_51ab90();
};
void G11Vw::view_51ab90()
{
    f1b0 = f1ec;
    f1fc = f1a4 + f1ec;
    f200 = f1a8 + f1f0;
    f1b0 = f1ec;
    f1b4 = f1f0;
    map_entity_table.notify_all();
    G11Rc r = {0, 0, 0x27f, 0x1df};
    g_5a7aa4.dirty_region_add_rect(r);
}
