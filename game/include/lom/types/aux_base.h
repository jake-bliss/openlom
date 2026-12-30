#pragma once

struct AuxBase {
    ~AuxBase(); virtual void scalar_dtor_slot(unsigned);
    char p08[0x60 - 8];
    unsigned flags;
    char p64[0x88 - 0x64];
    int f88;
    int f8c;
    int f90;
    char p94[0xa0 - 0x94];
};
