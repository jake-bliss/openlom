#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
struct O50dfd0 {
    void m(lom_iptr, int, void *) __asm__("__ZN10FieldTable7pop_idxEP10GameScriptiPv");
};
extern O50dfd0 terrain_sprite_type_field_table;
struct T50dfd0 {
    void tsprite_type_set_field(lom_iptr a, int b);
};
void T50dfd0::tsprite_type_set_field(lom_iptr a, int b)
{
    terrain_sprite_type_field_table.m(a, b, this);
}
