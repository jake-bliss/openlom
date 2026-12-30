#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G1CTab578090 {
    char b[8];
    bool f4d6220(void *, int, void *) __asm__("__ZN10FieldTable7pop_idxEP10GameScriptiPv");
char lom_gap_0[8]; };
extern G1CTab578090 turn_alarm_field_table;
struct G1CW410d30 {
    bool script_set_current_turn_alarm_data(void *a, int b);
};
bool G1CW410d30::script_set_current_turn_alarm_data(void *a, int b)
{
    return turn_alarm_field_table.f4d6220(a, b, this);
}
