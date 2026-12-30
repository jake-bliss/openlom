#include "../../include/lom/unit.h"
struct GameScript;
struct O4ef8c0 {
    void m(GameScript *, int, void *) __asm__("__ZN10FieldTable8push_idxEP10GameScriptiPv");
};
extern O4ef8c0 spell_info_field_table;
struct T4ef8c0 {
    void spell_info_push_field(GameScript *a, int b) __asm__("__ZN7T4ef8c021spell_info_push_fieldEli");
};
void T4ef8c0::spell_info_push_field(GameScript *a, int b)
{
    spell_info_field_table.m(a, b, this);
}
