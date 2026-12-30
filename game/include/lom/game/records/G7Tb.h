#pragma once
struct G7Tb {
    char *base;
    int p4; int  p8; int  n;
    char lom_gap_0[4]; char q[0x1b8 - 0x10];
    char lom_gap_1[24]; int f1b8;
    void region_map_label_connectivity() __asm__("__ZN4G9Tm29region_map_label_connectivityEv");
    int map_same_region(int a, int b);
};
