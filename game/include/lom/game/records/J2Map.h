#pragma once
struct J2Map {
    char p00[0x64];
    char lom_gap_0[84]; J2Loc *locs;
    int nlocs;
    void f4a90b0(int a) __asm__("__ZN10MapX4a90b09fn_4a90b0Ei");
    void map_zero_visibility();
};
