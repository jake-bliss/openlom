#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_t4fbff0.h"
struct O4a90b0 {
    void f519b30(int a) __asm__("__ZN4E4Lt35map_view_project_and_light_verticesEi");
};
extern O4a90b0 g_5876d0;
struct MapX4a90b0 : Map {
    void fn_4a90b0(int a);
};
void MapX4a90b0::fn_4a90b0(int a)
{
    if (cells == 0)
        return;
    if (track_vis == 0) {
        for (int i = 0; i < cells_count; i++) {
            if ((locs[i].flags & 0x200) == 0)
                cells[i].vis = 0;
        }
    } else {
        int bit = (1 << a) & 0xff;
        if (bit == 0)
            return;
        for (int i = 0; i < cells_count; i++)
            cells[i].vis = EF(short, 128);
        for (int j = 0; j < loc_count; j++) {
            if (locs[j].flags & bit)
                core_helper_4a9220(j, 0, EF(int, 136), a);
        }
    }
    if (f08 != 0) {
        int last = (ch - 1) * cw;
        for (int x = 0; x < cw; x++) {
            cells[x].vis = 0x80;
            cells[last + x].vis = 0x80;
        }
        int row = 0;
        for (int y = 0; y < ch; y++) {
            cells[row].vis = 0x80;
            cells[row + cw - 1].vis = 0x80;
            row += cw;
        }
    }
    ((T4fbff0 *)&table)->entity_table_reveal_sight(-1);
    g_5876d0.f519b30(1);
}
