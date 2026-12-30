#include "../../include/lom/unit.h"
#include <math.h>
#pragma intrinsic(cos, sin, atan2, sqrt)
extern double g_54d6d0;
extern double g_54d6d8;
extern float g_54d6e0;
extern int g_5af144;
struct G3VGrid {
    char p[0x40];
    int w, h;
    int f45ac40() __asm__("__Z16team_for_currentv");
    int view_relative_to_actual(int *px, int *py);
};
int G3VGrid::view_relative_to_actual(int *px, int *py)
{
    if (*px >= 0 && *px < 100 && *py >= 0 && *py < 100) {
        int d = f45ac40();
        float x = *px - g_54d6d8;
        float y = *py - g_54d6d8;
        float ang = (float)atan2(*py - g_54d6d8, *px - g_54d6d8);
        float r = (float)sqrt((double)x * x + (double)y * y);
        float bb = (float)-(d * g_54d6d0);
        double ca = cos((double)ang);
        double sa = sin((double)ang);
        double cb = cos(-(d * g_54d6d0));
        double sb = sin((double)bb);
        double rw = (w * (double)g_54d6e0) * r;
        double rh = (h * (double)g_54d6e0) * r;
        int dx = (int)(ca * rw * cb - sa * rh * sb);
        int dy = (int)(sa * rh * cb + ca * rw * sb);
        int q = dx * dx + dy * dy;
        if (q > g_5af144 * g_5af144) {
            float k = (float)(g_5af144 / sqrt((double)q));
            dx = (int)floor((double)dx * k);
            dy = (int)floor((double)dy * k);
        }
        *px = w / 2 + dx;
        *py = h / 2 + dy;
        if (*px < 0)
            *px = 0;
        else if (*px >= w)
            *px = w - 1;
        if (*py < 0)
            *py = 0;
        else if (*py >= h)
            *py = h - 1;
        *py = h - *py;
        if (*py >= h)
            *py = h - 1;
        return 1;
    }
    *px = -1;
    *py = -1;
    return 0;
}
