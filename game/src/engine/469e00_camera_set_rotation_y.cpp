#include "../../include/lom/unit.h"
#include <math.h>
extern double g_54d7e8;
extern double g_54d7f0;
#define F(o) (*(float *)((char *)this + (o)))
struct G3FLtC {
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
    void camera_set_rotation_y(float a);
};
void G3FLtC::camera_set_rotation_y(float a)
{
    double t = a * g_54d7e8 * g_54d7f0;
    F(80) = a;
    float s = (float)sin(t);
    F(252) = 1.0f;
    F(292) = 1.0f;
    float c = (float)cos(t);
    F(232) = c;
    F(264) = s;
    F(240) = -s;
    F(272) = c;
    upd();
}
