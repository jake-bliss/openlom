#pragma once
struct __attribute__((aligned(8))) G6Font {
    int p0; char lom_gap_0[4]; int  p4; int  h;
    int font_line_break_length(const char *s, int x) __asm__("__ZN6G4CFnt22font_line_break_lengthEPci");
    void f47f230(G6Pl *o, char *s, void *r, int p, int n, int c) __asm__("__ZN6E1Wrap22font_draw_wrapped_textEPvPcPiiii");
};
