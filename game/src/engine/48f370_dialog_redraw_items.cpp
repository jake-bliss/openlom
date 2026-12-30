#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
extern char g_5a7a14[];
extern char g_5a7aa4[];
void G5Win::dialog_redraw_items(int a, int b)
{
    int i = 0;
    while (i < (((lom_win *)(this))->f50)) {
        ((G6W44 *)((((lom_win *)(this))->f4c) + i * LOM_URSZ))->f48f230(a, b);
        i++;
    }
    int *p = ((G5ImpY *)&imp_table)->graphic_get_doodad(*(int *)((char *)this + (12)));
    if (p != 0 && (*(unsigned char *)(lom_cld(8, &(*p)) + 40) & 0x10) != 0) {
        G5Rect lr;
        this->dialog_bounds(&lr);
        ((G5Rg2 *)&g_5a7aa4)->dirty_region_add_rect(lr);
        ((G5Rg2 *)&g_5a7a14)->dirty_region_add_rect(lr);
        ((G5Reg *)&g_res)->f500650(lr);
    }
}
