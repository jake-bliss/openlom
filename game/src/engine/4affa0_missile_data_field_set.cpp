#include "../../include/lom/unit.h"
struct GameScript;
struct O4affa0 {
    void m(GameScript *, int, void *) __asm__("__ZN10FieldTable7pop_idxEP10GameScriptiPv");
};
extern O4affa0 missile_field_registry;
struct T4affa0 {
    void missile_data_field_set(GameScript *a, int b) __asm__("__ZN7T4affa022missile_data_field_setEli");
};
void T4affa0::missile_data_field_set(GameScript *a, int b)
{
    missile_field_registry.m(a, b, this);
}
