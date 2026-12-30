#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
#include "../../include/lom/lp64.h"
extern float g_54de2c;
int G10Ob::imp_sprite_play_wrap_forward()
{
    int r = 0;
    float n = (float)*(unsigned short *)(G2C(lom_iptr, 88) + 2);
    while (G2C(float, 96) >= n && r == 0) {
        float f = G2C(float, 96) - n;
        G2C(float, 96) = f;
        if (G2C(short, 140) != 0) {
            short s = G2C(short, 140) - 1;
            G2C(short, 140) = s;
            if (s == 0) {
                if (f >= n)
                    G2C(float, 96) = n - g_54de2c;
                r = 1;
                unsigned char *q = G2C(unsigned char *, 80);
                G2C(unsigned short, 140) = (unsigned short)(q[3] << ((q[0] & 7) == 4));
            }
        }
    }
    return r;
}
