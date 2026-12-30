#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#ifdef __LP64__
#define G4C_BB (surf[1])
#define G4C_S0 (surf[0])
#else
#define G4C_BB PF(this, G4CSurf *, 0x688)
#define G4C_S0 PF(this, int, 0x684)
#endif
void G4CGfx::display_present_back_buffer()
{
    if (PF(this, int, 11996) == 0 && PF(this, int, 144204) != 0 && app_quit_flag == 0) {
        int a = PF(this, G4CWh, 848).f4c9810();
        if (G4C_S0 != 0) {
            G4CUi *u = (G4CUi *)((char *)this + (153792));
            if (a != 0)
                u->cursor_show_system();
            else
                u->f471950();
            if (PF(this, int, 344120) != 0)
                dd->waitvb(1, 0);
            if (surf[0]->fast(0, 0, G4C_BB, 0, 0) == (int)0x887601c2) {
                display_restore_primary();
                surf[0]->fast(0, 0, G4C_BB, 0, 0);
            }
            if (a == 0)
                u->cursor_overlay_erase();
            PF(this, int, 143944) = 0;
            PF(this, int, 143952) = 0;
            PF(this, int, 143956) = 0;
        }
    }
}
