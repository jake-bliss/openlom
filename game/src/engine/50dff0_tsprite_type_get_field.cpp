#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
struct O50dff0 {
    void m(lom_iptr, int, void *) __asm__("__ZN10FieldTable8push_idxEP10GameScriptiPv");
};
extern O50dff0 terrain_sprite_type_field_table;
struct T50dff0 {
    void tsprite_type_get_field(lom_iptr a, int b);
};
void T50dff0::tsprite_type_get_field(lom_iptr a, int b)
{
    terrain_sprite_type_field_table.m(a, b, this);
}
