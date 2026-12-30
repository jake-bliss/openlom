#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/lp64.h"
extern char g_5aa2f4[];
extern char g_5aa60c[];
extern char g_5aa614[];
void G4CUi::cursor_overlay_erase()
{
    ((G4CBox *)((char *)this + (344)))->f471490();
    ((G4CBox *)((char *)this + (432)))->f471490();
    ((G4CBox *)((char *)this + (176)))->f471490();
    ((G4CBox *)&g_5aa60c)->f471490();
    lom_iptr p = LOM_P2I(&g_5aa2f4);
#ifdef __LP64__
    int n = 4;
#endif
    do {
        if (*LOM_I2P(int *, p - ( 72 )) != 0) {
            (LOM_I2P(G4CBox *, p))->f471490();
            (LOM_I2P(G4CBox *, p + ( 160 )))->f471490();
        }
        p += (328);
#ifdef __LP64__
    } while (--n != 0);
#else
    } while (p < LOM_P2I(&g_5aa614));
#endif
    char *q = (char *)this + (584);
    for (int i = 4; i != 0; i--) {
        ((G4CBox *)q)->f471490();
        q += (88);
    }
}
