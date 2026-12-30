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
    void imp_angle_set_and_refresh_frame(float a);
};
void G10Ang::imp_angle_set_and_refresh_frame(float a)
{LOM_UNSHIFTED("src/eng/4f2c40_imp_angle_set_and_refresh_frame.cpp: view unknown step: T:G10Ang@src/eng/4f2c40_imp_angle_set_and_refresh_frame.cpp + 0x0 as T:G10Rs@src/eng/4f2da0_obj_reset_4f2da0.cpp");
    float t = a;
    if (t >= angle_full_circle)
        t = a - angle_full_circle;
    if (t < float_zero_angle)
        t = t - g_54de20;
    v = t;
#ifdef __LP64__
    G10Ob *o = (G10Ob *)((char *)this - sizeof(void *));
#else
    G10Ob *o = (G10Ob *)((char *)this - 4);
#endif
    unsigned r = o->imp_sprite_direction_frame();
    o->f4f2f70(r);
}
