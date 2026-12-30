#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl atan2(double, double);
extern "C" double __cdecl cos(double);
extern "C" double __cdecl sin(double);
extern "C" double __cdecl fabs(double);
#pragma intrinsic(sqrt, atan2, cos, sin, fabs)
extern const double double_half_missile;
extern const double g_54dba0;
extern const float g_54db68;
extern int g_5aec3c;
struct Pj4ae7e0 {
    void f469ae0(float *v) __asm__("__ZN8G3DLight16light_offset_posEPf");
};
extern Pj4ae7e0 g_5876d0;
struct Im4ae7e0 {
    int f49d890(unsigned type, int i) __asm__("__ZN7T49d89018cls9_lookup_49d890Eii");
    unsigned short *imp_seq_get_frame(unsigned type, int i, int k, unsigned *fl) __asm__("__ZN4G6Mp17imp_seq_get_frameEiiiPi");
};
#ifdef __LP64__
struct Fe4ae7e0 {
    short key, x, y;
};
struct Fr4ae7e0 {
    unsigned short b0 : 8;
    unsigned short n : 8;
    unsigned short w, h, p6;
    Fe4ae7e0 *ents;
};
struct Sw4ae7e0 {
    char p0[8];
    unsigned type;
    char pc[120 - 12];
    Im4ae7e0 *imp;
};
#define SW4AE7E0(e) EF(Sw4ae7e0 *, 0x2c)
#define SW4AE7E0_IMP SW4AE7E0(this)->imp
#define SW4AE7E0_TYPE SW4AE7E0(this)->type
#else
#define SW4AE7E0_IMP ((Im4ae7e0 *)EF(int *, 0x2c)[0x3c / 4])
#define SW4AE7E0_TYPE (EF(unsigned *, 0x2c)[1])
#endif
struct C94ae7e0 : Entity {
    void cls9_tu_4ae7e0(float *p1, float *p2, float *p3, short key);
};
void C94ae7e0::cls9_tu_4ae7e0(float *p1, float *p2, float *p3, short key)
{
#ifdef __LP64__
    { volatile short keyv = key; key = keyv; }
#endif
    int i;
    int neg = 0;
    if (lom_cld(8, (int *)((char *)this + (88))) == 0 || (*(Sw4ae7e0 * *)((char *)this + (88)))->imp == 0) {
        *p1 = 0;
        *p2 = 0;
    } else {
        Im4ae7e0 *imp = (*(Sw4ae7e0 * *)((char *)this + (88)))->imp;
        struct __attribute__((aligned(8))) Fr {
            unsigned fl;
            char lom_gap_0[4]; float w[5];
            int pad1[8];
            char lom_gap_1[4]; float v1[5];
            int pad2[6];
            int present[8];
            int xy[8][2];
        } f;
        int *cp = f.present;
        int *cx = &f.xy[0][1];
        for (i = 0; i < 8; i++) {
            unsigned type = (*(Sw4ae7e0 * *)((char *)this + (88)))->type;
            *cp = 0;
            int n = imp->f49d890(type, i);
            for (int k = 0; k < n; k++) {
                unsigned short *p = imp->imp_seq_get_frame((*(Sw4ae7e0 * *)((char *)this + (88)))->type, i, k, &f.fl);
                if (p != 0) {
#ifdef __LP64__
                    Fr4ae7e0 *fr = (Fr4ae7e0 *)p;
                    short *e = 0;
                    for (int j = 1; j < fr->n; j++) {
                        if (key == fr->ents[j].key) {
                            e = &fr->ents[j].x;
                            break;
                        }
                    }
#else
                    int j = 1;
                    int cnt = *p >> 8;
                    short *e;
                    if (j < cnt) {
                        short *tb = *(short **)(p + 4);
                        short *q = tb;
                        do {
                            q = q + 3;
                            if (key == *q) {
                                e = tb + j * 3 + 1;
                                goto found;
                            }
                            j++;
                        } while (j < cnt);
                    }
                    e = 0;
                found:
#endif
                    if (e != 0) {
                        int v = e[0];
                        if (f.fl & 1) {
                            v = -v;
                            neg = 1;
                        }
                        cx[-1] = v;
                        *cx = e[1];
                        *cp = 1;
                    }
                }
            }
            cx += 2;
            cp++;
        }
        int sel = (g_5aec3c + EF(int, 136) + 1) & 7;
        if (f.present[0] != 0 && f.present[4] != 0 && f.present[2] != 0) {
            double midx = (f.xy[0][0] + f.xy[4][0]) * double_half_missile;
            double dx0 = f.xy[0][0] - midx;
            double dx2 = f.xy[2][0] - midx;
            double midy = (f.xy[0][1] + f.xy[4][1]) * double_half_missile;
            f.v1[0] = g_54db68;
            f.v1[1] = g_54db68;
            f.v1[2] = 0;
            double ang = atan2(dx0, dx2);
            g_5876d0.f469ae0(f.v1);
            f.w[0] = 0;
            f.w[1] = 0;
            f.w[2] = 1.0f;
            g_5876d0.f469ae0(f.w);
            float sq = (float)sqrt(double_half_missile);
            double dz = -fabs(f.w[4] - f.v1[4]);
            f.w[0] = sq;
            f.w[1] = (g_5aec3c & 2) ? sq : -sq;
            f.w[2] = 0;
            g_5876d0.f469ae0(f.w);
            double ratio = sqrt(dx0 * dx0 + dx2 * dx2) / fabs((double)(f.w[3] - f.v1[3]));
            *p3 = (float)(midy / dz);
            double a = (double)((EF(int, 136) - 2) & 7) * g_54dba0;
            if (neg != 0 && sel > 4)
                a = a - ang;
            else
                a = a + ang;
            double c = cos(a);
            double s = sin(a);
            *p1 = (float)(c * ratio);
            *p2 = (float)(s * ratio);
            return;
        }
        *p1 = 0;
        *p2 = 0;
    }
    *p3 = 1.0f;
}
