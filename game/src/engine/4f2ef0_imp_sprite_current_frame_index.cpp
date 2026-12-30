#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
#include "../../include/lom/lp64.h"
unsigned short G10Ob::imp_sprite_current_frame_index()
{
    unsigned short *w = G2C(unsigned short *, 80);
    unsigned u;
    if ((*w & 7) == 4 && (G2C(unsigned char, 140) & 1) != 0)
        u = 1;
    else
        u = 0;
    if (((G2C(unsigned, 60) & 0x200) ^ ((*w & 0x4000) >> 14) ^ u) != 0) {
        return (unsigned short)(*(short *)(G2C(lom_iptr, 88) + 2) - (short)(int)G2C(float, 96)) - 1;
    }
    return (unsigned short)(int)G2C(float, 96);
}
