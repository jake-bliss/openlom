#include "../../include/lom/unit.h"
extern float g_557860[16];
void __cdecl g3_4a4750(float *a, float *b, float *out) __asm__("__Z8mat4_mulPfS_l");
struct G3DMat {
    virtual void vp_();
    char p[0xa0];
    float m0[16];
    float m1[16];
    float m2[16];
    float m3[16];
};
struct G3GLight : G3DMat {
    virtual void upd();
};
void G3GLight::upd()
{
    float t0[16];
    float t1[16];
    g3_4a4750(m1, m2, t0);
    g3_4a4750(t0, m0, t1);
    g3_4a4750(t1, g_557860, m3);
}

__asm__(".weak_definition __ZTV8G3GLight");
