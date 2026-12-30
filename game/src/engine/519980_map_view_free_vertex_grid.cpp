#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/view_cam.h"
struct G11Fg : ViewCam {
    void map_view_free_vertex_grid();
};
void G11Fg::map_view_free_vertex_grid()
{
    if (rows) {
        field_1ac -= (f202b4 * 8 + 4) * f202b0;
        for (int i = 0; i < f202b0; i++) {
            if (rows[i])
                eng_dbg_free(rows[i], eng_dbg_file, 0x3f6, 0);
        }
        if (rows)
            eng_dbg_free(rows, eng_dbg_file, 0x3f6, 0);
        rows = 0;
    }
}
