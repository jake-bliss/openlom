#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G11Af {
    char p[0x30];
    char lom_gap_0[48]; unsigned flags;
    unsigned army_is_moving_stealthily();
};
unsigned G11Af::army_is_moving_stealthily()
{
    return flags >> 29 & 1;
}
