#pragma once

struct ResSlot {
    int owner;
    char pad_004[0x2e8 - 4];
    int state;
    char pad_2ec[0x400 - 0x2ec];
    unsigned sel_get_current_unit_mask() __asm__("__ZN5G12Z525sel_get_current_unit_maskEv");
    void f52d6f0(int) __asm__("__ZN4G12Z7f52d6f0Ei");
};

#ifdef __LP64__
static_assert(sizeof(ResSlot) == 0x400 && __builtin_offsetof(ResSlot, state) == 0x2e8, "");
#endif
