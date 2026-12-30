#pragma once
struct TdB9 {
    int loaded;
    char p04[0x10];
    char lom_gap_0[12]; int count;
    char lom_gap_1[4]; char p18[8];
    char lom_gap_2[8]; int *refs;
    int lookup(int tile) __asm__("__ZN4G11L15list_get_508f10Ei");
    int attr(int idx, int which) __asm__("__ZN1S1fEii$b37581ed");
    void init() __asm__("__ZN5G11Ix25tileset_build_match_indexEv");
};
