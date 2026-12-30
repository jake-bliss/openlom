#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/lp64.h"
extern char g_5aa374[];
extern char g_5aa62c[];
extern char g_5aa694[];
void G4CUi::cursor_warp(int x, int y, int c)
{
    if (g_5a7adc != 0) {
        if (c == 0) {
            f114 = 0;
            f14c = 0;
            int *p = (int *)((char *)this + (648));
            for (int i = 4; i != 0; i--) {
                *p = 0;
                p += (22);
            }
            f90 = 0;
            PF(LOM_P2I(&g_5aa62c), int, 0) = 0;
#ifdef __LP64__
            int *pp = (int *)((char *)&g_5aa12c + (776));
            for (int k = 4; k != 0; k--) {
                *pp = 0;
                pp[(40)] = 0;
                pp += (82);
            }
#else
            for (lom_iptr q = LOM_P2I(&g_5aa374); q < LOM_P2I(&g_5aa694); q += 200) {
                PF(q, int, -0x60) = 0;
                PF(q, int, 0) = 0;
            }
#endif
        }
        cursor_set_position(x, y);
        SetCursorPos(x, y);
    }
}
