#include "../../include/lom/unit.h"
struct R4ad0d0 {
    void *at(int) __asm__("__ZN7RecList11cls9_rec_atEi");
};
extern R4ad0d0 spell_missile_type_table;
struct __attribute__((aligned(8))) T4ad0d0 {
    char p[0x64];
    char lom_gap_0[68]; int f64;
    void *missile_get_type();
};
void *T4ad0d0::missile_get_type()
{
    return spell_missile_type_table.at(f64);
}
