#pragma once

struct __attribute__((aligned(8))) Player {
    union {
        char b[0x1d84];
        struct { char pad_n0[5920]; unsigned int field_15d8; };
        struct { char pad_0[3392]; int field_cfc; char pad_n3396[4]; int field_d04; int field_d08; int field_d0c; char pad_n3412[2460]; int f15a8; };
    };                              
char lom_gap_0[828]; };
