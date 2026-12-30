#pragma once

#include "../lp64.h"
#include "unit_slot.h"

struct Entity;

struct ArmySlots {
    int f415470() __asm__("__ZN5ArmyH17unit_slot_is_boatEv");
    int unit_get_attr_total(int, int *) __asm__("__ZN5G12Sl19unit_get_attr_totalElPi");
};

struct ArmyHead : Entity {
    char pad_94[0x98 - 0x94];
    int unit_count;
    char pad_9c[0xa0 - 0x9c];
    int f50;
    char pad_a4[0xa8 - 0xa4];
    int f54;
    char pad_ac[0xb0 - 0xac];
    lom_iptr f58;
    int f5c;
    int f60;
    int f64;
    char pad_c4[0xc8 - 0xc4];
    int f68;
    int pad_cc;
    int f6c;
    int pad_d4;
    int f70;
    int pad_dc;
    int f74;
    int pad_e4;
    unsigned char f78;
    char pad_e9[0xf0 - 0xe9];
    int f7c;
    char pad_f4[0x178 - 0xf4];
    unsigned char command;
    unsigned char fc1;
    short command_arg;
    char pad_17c[0x180 - 0x17c];
    union { ArmySlots sub; char fc4[0x888 - 0x180]; Slot4c slots[15]; };
};

#ifdef __LP64__
static_assert(sizeof(ArmyHead) == 2184, "");
#endif
