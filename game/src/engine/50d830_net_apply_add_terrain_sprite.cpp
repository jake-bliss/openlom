#include "../../include/lom/unit.h"
struct P50d830 {
    int a, b, c;
};
struct T50d830 {
    void g(int, int, int) __asm__("__ZN4GS5022map_add_terrain_spriteEiii");
    void net_apply_add_terrain_sprite(P50d830 *p);
};
void T50d830::net_apply_add_terrain_sprite(P50d830 *p)
{
    g(p->a, p->b, p->c);
}
