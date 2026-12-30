#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
extern int g_573250;
extern float g_57324c;
extern unsigned g_584a90;
int G10Ob::imp_sprite_tick_by_time()
{
    float t = G2C(float, 104) * G2C(float, 100) * 0.00016666667f;
    if (g_573250 != 0)
        t = t * ((double)g_584a90 / (int)(1000.0f / g_57324c));
    int r;
    if (t >= 0.0f) {
        r = imp_sprite_advance_frame(t);
        if (r != 0)
            r = imp_sprite_play_wrap_forward();
    } else {
        r = imp_sprite_retreat_frame(t);
        if (r != 0)
            r = imp_sprite_play_wrap_backward();
    }
    return r;
}
