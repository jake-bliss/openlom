#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct R4a6400 {
    void f518560(int) __asm__("__ZN7T5185609tu_518560Ei");
};
extern R4a6400 g_5876d0;
struct __attribute__((aligned(8))) M4a6400 : Map {
    void map_rotate_view(float d);
};
void M4a6400::map_rotate_view(float d)
{
    ang = ang + d;
    int q = (int)ang;
    ang = (float)(q % 360);
    idx = (int)(ang * 0.022222222222222223 - 1.0);
    g_5876d0.f518560(idx);
}
