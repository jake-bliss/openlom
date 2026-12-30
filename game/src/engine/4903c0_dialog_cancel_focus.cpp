#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
void dialog_cancel_focus()
{
    if (g_583610w != 0)
        ((G5Win *)g_583610w)->dialog_item_set_focus(0);
    g_583610w = 0;
}
