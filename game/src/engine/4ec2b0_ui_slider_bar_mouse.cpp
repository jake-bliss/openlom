#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Lo::ui_slider_bar_mouse(int msg, int x, int y)
{
    if (id0 >= 0) {
        if (msg != 0x200 && msg != 0x202) {
            id0 = -1;
            return 1;
        }
        if (ui_slider_bar_drag_divider(x, y) == 0) {
            id0 = -1;
            return 1;
        }
        ui_slider_bar_run_callback(msg, 1, id0);
        if (msg == 0x202) {
            id0 = -1;
            return 1;
        }
        } else {
        if (msg == 0x201) {
            id0 = ui_slider_bar_hit_divider(x, y);
            if (id0 >= 0) {
                ui_slider_bar_run_callback(0x201, 1, id0);
                return 1;
            }
            int k = f4ebdf0(x, y);
            if (k >= 0) {
                ui_slider_bar_run_callback(0x201, 0, k);
                return 1;
            }
        }
        if (msg == 0x202) {
            if (n == 1)
                id0 = 0;
            if (ui_slider_bar_drag_divider(x, y) == 0) {
                id0 = -1;
                return 1;
            }
            ui_slider_bar_run_callback(0x202, 1, id0);
            id0 = -1;
        }
        if (msg == 0x204) {
            int k = ui_slider_bar_hit_divider(x, y);
            ui_slider_bar_run_callback(0x204, 1, k);
        }
    }
    return 1;
}
