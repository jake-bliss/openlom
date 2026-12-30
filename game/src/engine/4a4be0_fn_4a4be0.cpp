#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
struct TdQ {
    int tileset_load(lom_iptr v) __asm__("__ZN6TsLoad12tileset_loadEPKc");
};
struct ObjQ {
    void f512300(void *p, int z) __asm__("__ZN5G11Lg31pal_change_texture_light_tablesEli");
};
struct RmQ {
    void f495b00(void *p) __asm__("__ZN7S12Core2goEP6S12Src");
};
extern ObjQ g_5876d0;
extern char g_587954[];
struct MapY : Map {
    int fn_4a4be0(lom_iptr v);
};
int MapY::fn_4a4be0(lom_iptr v)
{
    int r = ((TdQ *)&tiledefs)->tileset_load(v);
    if (r) {
        g_5876d0.f512300((char *)this + (436), 0);
        ((RmQ &)g_584ae8).f495b00(g_587954);
    }
    return r;
}
