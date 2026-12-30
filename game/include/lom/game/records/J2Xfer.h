#pragma once
struct J2Xfer {
    unsigned mask;
    char p04[0x4b2c - 4];
    J2Snet *snet;
    int f4b6f10() __asm__("__Z16const_one_4b6f10v");
    int net_send_file_compressed(int kind, int who, int c);
};
