#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#define G4C_BB (surf[1])
#define G4C_RB (surf[2])
#else
#define G4C_BB PF(this, G4CSurf *, 0x688)
#define G4C_RB PF(this, G4CSurf *, 0x68c)
#endif
void G4CGfx::display_unlock_render_buffer(int *p)
{
#ifdef __LP64__
    G4CStat *st = (G4CStat *)p;
    ddraw_check_result(G4C_RB->unlock(LOM_I2P(void *, st->a)), "DDSURFACE[RENDERBUFFER]->Unlock((LPVOID)gp->m_ptr)");
    st->a = 0;
#else
    ddraw_check_result(G4C_RB->unlock((void *)*p), "DDSURFACE[RENDERBUFFER]->Unlock((LPVOID)gp->m_ptr)");
    *p = 0;
#endif
}
