#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct G10Qs { void f5305b0(unsigned v) __asm__("__ZN5D5Sel27sel_handle_combat_group_keyEi"); };
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/app_obj.h"
struct __attribute__((aligned(8))) G10Pv : AppObj {
    int post_504740(unsigned short v);
};
int G10Pv::post_504740(unsigned short v)
{
#ifdef __LP64__
    { volatile unsigned short vv = v; v = vv; }
#endif
    char *s = (char *)this + (sel << 10);
    if (*(int *)(s + (146212)) == 3) {
        int x = v;
        if ((x >= 1000 && x <= 1009) || (x >= 2000 && x <= 2009) || (x >= 3000 && x <= 3009) || (x >= 4000 && x <= 4009)) {
            ((G10Qs *)(s + (145468)))->f5305b0(x);
            return 1;
        }
    }
    return 0;
}
