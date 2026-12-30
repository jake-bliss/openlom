#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
struct Self {
    lom_iptr bldg_tu_43c360(int a, int b, int c, int d);
    int e(int, int, int, int) __asm__("__ZN9Rec58bArr23building_info_list_findEiiii");
    lom_iptr f(int) __asm__("__ZN8Rec58Arr22building_info_list_getEi");
};
lom_iptr Self::bldg_tu_43c360(int a, int b, int c, int d)
{
    return f(e(a, b, c, d));
}
