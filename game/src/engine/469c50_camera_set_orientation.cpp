#include "../../include/lom/unit.h"
#include <math.h>
#define F(o) (*(float *)((char *)this + (o)))
struct G3FLtD {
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
    void camera_set_orientation(float a, float b);
};
void G3FLtD::camera_set_orientation(float a, float b)
{
    float c1 = (float)cos(a);
    F(168) = 1.0f;
    F(228) = 1.0f;
    F(252) = 1.0f;
    F(292) = 1.0f;
    float s1 = (float)sin(a);
    F(188) = c1;
    F(192) = -s1;
    F(204) = s1;
    F(208) = c1;
    float c2 = (float)cos(b);
    float s2 = (float)sin(b);
    F(232) = c2;
    F(240) = s2;
    F(264) = -s2;
    F(272) = c2;
    upd();
}
