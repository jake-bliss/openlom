#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g9sx.h"
extern char g_556604[];
struct G {
    int m(G9Sx *, int, void *) __asm__("__ZN10FieldTable8push_idxEP10GameScriptiPv");
};
extern G g_578f60;
struct Self {
    void op_building_get_data_field(G9Sx *a, int b) __asm__("__ZN4Self26op_building_get_data_fieldEP1Qi");
};
void Self::op_building_get_data_field(G9Sx *a, int b)
{
    if (!g_578f60.m(a, b, this))
        a->script_raise_error_message((const char *)&g_556604);
}
