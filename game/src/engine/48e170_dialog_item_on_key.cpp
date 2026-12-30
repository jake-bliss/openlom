#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/direct.h"
extern char imp_table[];
int G5Win2::dialog_item_on_key(int a, int b)
{
    G5ImpP *o = ((G5ImpY *)&imp_table)->graphic_get_edit_box(*(int *)((char *)this + (16)));
    if (o != 0) {
        if (o->f497b00(a, b) != 0) {
            int *p = ((G5Reg *)&g_res)->display_lock_back_buffer();
            if (p != 0) {
                g5_reg[0] = 0;
                g5_reg[2] = 0;
                g5_reg[3] = 0;
                ((G5Win *)this)->dialog_item_draw(p, 1);
                ((G5Reg *)&g_res)->display_unlock_back_buffer(p);
                G5Rect lr;
                G5Rect *r = ((G5Win *)this)->dialog_item_bounds(&lr);
                ((G5Reg *)&g_res)->f500650(*r);
                ((G5Reg *)&g_res)->f476c20();
                return 1;
            }
            OutputDebugStringA(g5_s55c340);
            return 1;
        }
    }
    return 0;
}
