#pragma once
struct G6Rs {
    char p0[8];
    char lom_gap_0[8]; G6Pa *pal;
    char pc[0x18 - 0xc];
    char lom_gap_1[4]; int sz;
    void f4f5800() __asm__("__ZN5G10Fr15imp_record_freeEv");
};
