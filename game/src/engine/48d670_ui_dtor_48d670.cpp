#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
G5Ui::~G5Ui()
{
    dialog_free_items();
    surface_memory_bytes = surface_memory_bytes - 0x20;
}
