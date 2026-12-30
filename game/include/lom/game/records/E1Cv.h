#pragma once
struct E1Cv {
    lom_iptr a0; int w; char lom_gap_0[4]; int  h;
    char lom_gap_1[4]; char rest[0x20 - 12];
    void surface_allocate(int w, int h, int a) __asm__("__ZN4G6Pl16surface_allocateEiii");
    int f47efd0(int r, int g, int b) __asm__("__ZN5D1Pal26font_surface_nearest_colorEiii");
    void f497270(int a, int b, int c, int d, int e) __asm__("__ZN4D1Fr9fill_rectEiijit");
    void f4946d0(int a, int b, int c, int d, int e) __asm__("__ZN4D4Ln17surface_draw_lineEiiiii");
char lom_gap_2[20]; };
