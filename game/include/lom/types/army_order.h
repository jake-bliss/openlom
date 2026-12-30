#pragma once

struct __attribute__((aligned(8))) ArmyOrder {
    int kind; char lom_gap_0[4]; int target; char lom_gap_1[4]; int dest; char lom_gap_2[4]; int f0c;
    char lom_gap_3[4]; unsigned char field_10; char pad_n33[23];
    char path[1];
};

#ifdef __LP64__
static_assert(__builtin_offsetof(ArmyOrder, target) == 8 && __builtin_offsetof(ArmyOrder, dest) == 16, "");
static_assert(__builtin_offsetof(ArmyOrder, f0c) == 24 && __builtin_offsetof(ArmyOrder, path) == 56, "");
#endif
