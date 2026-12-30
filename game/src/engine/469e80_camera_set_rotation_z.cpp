#include "../../include/lom/unit.h"
#include <math.h>
extern double g_54d7e8;
extern double g_54d7f0;
#define F(o) (*(float *)((char *)this + (o)))
struct G3FLtB {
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
    void camera_set_rotation_z(float a);
};
void G3FLtB::camera_set_rotation_z(float a)
{
    double t = a * g_54d7e8 * g_54d7f0;
    F(84) = a;
    double s = sin(t);
    F(336) = 1.0f;
    F(356) = 1.0f;
    double c = cos(t);
    float cf = (float)c;
    F(296) = cf;
    F(312) = -(float)s;
    F(300) = (float)s;
    F(316) = cf;
    upd();
}
