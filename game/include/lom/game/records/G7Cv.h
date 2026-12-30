#pragma once
struct G7Cv {
    lom_iptr w0; int w4; char lom_gap_0[4]; int w8; LOM_PAD(40);
    void surface_allocate(int w, int h, int a) __asm__("__ZN4G6Pl16surface_allocateEiii");
    void f497270(int a, int b, int c, int d, int e) __asm__("__ZN4D1Fr9fill_rectEiijit");
};
