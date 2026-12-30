#pragma once
struct G1ASlot {
    int w0;
    int w4;
    int w8;
    char pc[0x24 - 0xc];
    unsigned f24;
    char p28[0x4c - 0x28];
    G1ARec *f521e00() __asm__("__ZN5G11Id20unit_type_get_recordEv");
    __int64 f522080(G1ARec *, int, int) __asm__("__ZN4D2Pq13ev_pop_522080EP4D2Poii");
};
