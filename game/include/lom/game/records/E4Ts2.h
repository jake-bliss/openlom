#pragma once
struct E4Ts2 {
    int f0, f4, f8;
    lom_iptr recs;
    lom_iptr f10; int m; lom_iptr f18;
    lom_iptr first;
    lom_iptr cnt;
    lom_iptr f24; int f28;
    int len;
    int outn;
    lom_iptr out;
    int *marks;
    void f5091c0() __asm__("__ZN5G11Ix25tileset_build_match_indexEv");
    int *tileset_self_match(int sel);
};
