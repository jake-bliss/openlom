#define LOM_VIEW_lp64_15 return ( unsigned short * ) ( ( char * ) t + ( 720
#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j3.h"
static inline int J3clamp(int x)
{
    x = x > 0 ? x : 0;
    if (x > 255) x = 255;
    return x;
}
void B5876::f511ad0()
{
    unsigned char pal[768];
    f4a2380(g_5aea70, pal);
    unsigned short *row = lom_light_table(this);
    int n = 0;
    int j = 150;
    do {
        float f = (float)++n * 0.00390625f;
        if (j < 0) {
            unsigned short *p = row;
            unsigned char *q = pal;
            int c = 256;
            do {
                int r = (int)((float)(q[0] * 4) * f);
                int g = (int)((float)(q[1] * 4) * f);
                int b = (int)((float)(q[2] * 4) * f);
                r = J3clamp(r);
                g = J3clamp(g);
                b = J3clamp(b);
                *p++ = (unsigned short)(((g >> g_5853f8) << pixel_green_shift) + ((r >> g_5853f0) << pixel_red_shift) + ((b >> g_585400) << pixel_blue_shift));
                q += 3;
            } while (--c);
        } else if (j < 40) {
            double t = (double)j * 0.025f;
            if (t > 1.0f) t = 1.0f;
            else if (t < 0.0f) t = 0.0f;
            double u = 1.0f - t;
            unsigned short *p = row;
            unsigned char *q = pal;
            int c = 256;
            do {
                int r4 = q[0] * 4;
                int g4 = q[1] * 4;
                int b4 = q[2] * 4;
                int s = b4 + g4 + r4;
                double m = (double)s * 0.33333334f * t;
                int r = (int)(((double)r4 * u + m) * f);
                int g = (int)(((double)g4 * u + m) * f);
                int b = (int)(((double)b4 * u + m) * f);
                r = J3clamp(r);
                g = J3clamp(g);
                b = J3clamp(b);
                *p++ = (unsigned short)(((g >> g_5853f8) << pixel_green_shift) + ((r >> g_5853f0) << pixel_red_shift) + ((b >> g_585400) << pixel_blue_shift));
                q += 3;
            } while (--c);
        } else {
            unsigned short *p = row;
            unsigned char *q = pal;
            int c = 256;
            do {
                int s = (q[0] + q[2] + q[1]) * 4;
                int v = (int)((float)s * 0.33333334f * f);
                v = J3clamp(v);
                *p++ = (unsigned short)(((v >> g_5853f8) << pixel_green_shift) + ((v >> g_5853f0) << pixel_red_shift) + ((v >> g_585400) << pixel_blue_shift));
                q += 3;
            } while (--c);
        }
        row += 256;
        j--;
    } while (j > -0x6a);
}
