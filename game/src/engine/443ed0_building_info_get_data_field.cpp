#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
struct G {
    int m(lom_iptr, int, void *) __asm__("__ZN10FieldTable8push_idxEP10GameScriptiPv");
};
extern G g_579060;
struct Self {
    int building_info_get_data_field(lom_iptr a, int b);
};
int Self::building_info_get_data_field(lom_iptr a, int b)
{
    return g_579060.m(a, b, this);
}
