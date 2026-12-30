#include "../../include/lom/unit.h"
struct GameScript;
struct O4affc0 {
    void m(GameScript *, int, void *) __asm__("__ZN10FieldTable8push_idxEP10GameScriptiPv");
};
extern O4affc0 missile_field_registry;
struct T4affc0 {
    void missile_data_field_get(GameScript *a, int b) __asm__("__ZN7T4affc022missile_data_field_getEli");
};
void T4affc0::missile_data_field_get(GameScript *a, int b)
{
    missile_field_registry.m(a, b, this);
}
