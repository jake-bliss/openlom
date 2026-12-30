#include "../../include/lom/unit.h"
#include <math.h>
extern double g_54d7e8;
extern double g_54d7f0;
struct G3FLt {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void upd();
    int p0[0x48 / 4 - 1];
    float f48;
    char p1[0xa4 - 0x4c];
    float fa4;
    char p2[0xb8 - 0xa8];
    float fb8, fbc;
    char p3[0xc8 - 0xc0];
    float fc8, fcc;
    char p4[0xe0 - 0xd0];
    float fe0;
    void camera_set_rotation_x(float a);
};
void G3FLt::camera_set_rotation_x(float a)
{
    double t = a * g_54d7e8 * g_54d7f0;
    f48 = a;
    double s = sin(t);
    float sf = (float)s;
    fa4 = 1.0f;
    fe0 = 1.0f;
    double c = cos(t);
    float cf = (float)c;
    fb8 = cf;
    fc8 = -(float)s;
    fbc = (float)s;
    fcc = cf;
    upd();
}
