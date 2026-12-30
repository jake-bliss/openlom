#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
int G4CSnd::sound_manager_init_directsound()
{
    G4CSndI **pp = &i13b4;
    if (f533858(0, pp, 0) >= 0) {
        if ((*pp)->v6(g_584d54, 1) >= 0)
            return 1;
    }
    return 0;
}
