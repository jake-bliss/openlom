#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
void G6Sw::imp_player_release_surface()
{
    G6Dsc d;
    if (sk.surf) {
        d.sz = 0x6c;
        d.fl = 0;
        sk.surf->GetSurfaceDesc(&d);
        g_58372c -= d.pitch * d.h;
        sk.surf->Release();
        sk.surf = 0;
    }
}
