#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
extern float angle_full_circle;
extern float float_zero_angle;
extern float g_54de20;
struct G10Ang {
#ifdef __LP64__
    void *p0;
#else
    int p0;
#endif
    float v;
    void angle_set_4f2b80(float a);
};
void G10Ang::angle_set_4f2b80(float a)
{
    float t = a;
    if (t >= angle_full_circle)
        t = a - angle_full_circle;
    if (t < float_zero_angle)
        t = t - g_54de20;
    v = t;
}
