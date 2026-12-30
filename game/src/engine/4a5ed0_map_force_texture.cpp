#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct O4a5ed0 {
    void f5179f0(int a, int b) __asm__("__ZN7E4GBase2v4Eii");
};
extern O4a5ed0 g_5876d0;
struct MapX4a5ed0 : Map {
    int map_force_texture(int a, int b, int c);
    void f4a9d10(int) __asm__("__ZN4Self18core_helper_4a9d10Ei");
};
int MapX4a5ed0::map_force_texture(int a, int b, int c)
{
    if (cells == 0)
        return 0;
    int i = cell_index(a, b);
    if (cells[i].tile != c) {
        cells[i].tile = c;
        g_5876d0.f5179f0(i % cw, i / cw);
        f4a9d10(i);
    }
    return 1;
}
