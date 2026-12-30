#include "../../include/lom/unit.h"
struct GameScript;
struct O4ef8a0 {
    void m(GameScript *, int, void *) __asm__("__ZN10FieldTable7pop_idxEP10GameScriptiPv");
};
extern O4ef8a0 spell_info_field_table;
struct T4ef8a0 {
    void spell_info_pop_field(GameScript *a, int b) __asm__("__ZN7T4ef8a020spell_info_pop_fieldEli");
};
void T4ef8a0::spell_info_pop_field(GameScript *a, int b)
{
    spell_info_field_table.m(a, b, this);
}
