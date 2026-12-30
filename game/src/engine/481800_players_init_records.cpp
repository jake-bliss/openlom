#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/types/c_g12ru.h"
struct G5Gs5 : GameState { void players_init_records(); };
void G5Gs5::players_init_records()
{
    char *p = (char *)g_5a7d90;
    for (int n = 8; n != 0; n--) {
        ((G12Ru *)p)->f52b600();
        p += 0x400;
    }
}
