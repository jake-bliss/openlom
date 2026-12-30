#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g4cclip.h"
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/app_obj.h"
struct __attribute__((aligned(8))) G10Cp : AppObj {
    void clip_500650(int a, int b, int c, int d);
};
void G10Cp::clip_500650(int a, int b, int c, int d)
{
    if (field_22ff0 != 1) {
        int px = field_22fe0;
        a += px;
        c += px;
        int py = field_22fe4;
        b += py;
        d += py;
        if (a < px)
            a = px;
        if (b < py)
            b = py;
        if (c > field_22fe8 + a - 1)
            c = field_22fe8 + a - 1;
        if (d > field_22fec + b - 1)
            d = field_22fec + b - 1;
        Rect4 r;
        r.a = a;
        r.b = b;
        r.c = c;
        r.d = d;
        f22f08.dirty_region_add_rect(r);
        if (field_22ff0 == 2)
            f22f74.dirty_region_add_rect(r);
    }
}
