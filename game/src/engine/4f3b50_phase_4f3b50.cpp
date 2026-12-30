#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/file_windows.h"
extern float g_54de44, g_54de48, imp_facing_float_zero, imp_facing_minus_full_turn, imp_facing_half, imp_facing_minus_one, g_54de5c, imp_facing_half_turn;
struct E3Ph {
    unsigned w0;
    int w1;
};
void __cdecl phase_4f3b50(E3Ph *p, char *o, float t)
{
    union {
        unsigned u;
        short s[2];
    } loc;
    int r = 0;
    loc.s[0] = 0;
    unsigned char n = *((unsigned char *)o + 0xb);
    if (n > 1) {
        if (*((unsigned char *)o + 1) & 0x80) {
            int k = n * 2 - 2;
            float f = (float)(0x168 / (k * 2)) - ((t - g_54de44) - g_54de48);
            while (f < imp_facing_float_zero)
                f = f - imp_facing_minus_full_turn;
            while (!(f < g_54de48))
                f = f - g_54de48;
            float kk = (float)k;
            float x = f / (g_54de48 / kk);
            if (x <= kk * imp_facing_half) {
                loc.s[0] = (short)(int)x;
                p->w0 = loc.u;
                p->w1 = r;
                return;
            }
            loc.s[0] = (short)(int)((g_54de48 - f) / (g_54de48 / kk) - imp_facing_minus_one);
            r = 1;
            p->w0 = loc.u;
            p->w1 = r;
            return;
        }
        int k = n;
        float f = (float)(0x168 / (k * 2)) - ((t - g_54de5c) - g_54de48);
        if (f < imp_facing_float_zero)
            f = f - imp_facing_minus_full_turn;
        else if (!(f < g_54de48))
            f = f - g_54de48;
        loc.s[0] = (short)(int)(f / (g_54de48 / (float)k));
        p->w0 = loc.u;
        p->w1 = r;
    } else {
        if (!(t < imp_facing_half_turn))
            r = 1;
        p->w0 = loc.u;
        p->w1 = r;
    }
}
