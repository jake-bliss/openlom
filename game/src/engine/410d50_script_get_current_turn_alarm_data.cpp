#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G1CTab578090 {
    char b[8];
    bool f4d61e0(void *, int, void *) __asm__("__ZN10FieldTable8push_idxEP10GameScriptiPv");
char lom_gap_0[8]; };
extern G1CTab578090 turn_alarm_field_table;
struct G1CW410d50 {
    bool script_get_current_turn_alarm_data(void *a, int b);
};
bool G1CW410d50::script_get_current_turn_alarm_data(void *a, int b)
{
    return turn_alarm_field_table.f4d61e0(a, b, this);
}
