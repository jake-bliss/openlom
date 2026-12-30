#pragma once
struct __attribute__((aligned(8))) E1Font {
    int p0; char lom_gap_0[4]; int  p4; int  h;
    int font_line_break_length(const char *s, int x) __asm__("__ZN6G4CFnt22font_line_break_lengthEPci");
    int font_text_width(const char *s, int n) __asm__("__ZN4G4CT15font_text_widthEPhi");
    int f47f0a0(void *o, const char *s, int x, int y, int n, int flag, int cur) __asm__("__ZN6D1Font14font_draw_textEP5D1DstPhiiiii");
    void f47f230(void *pl, const char *s, int *rc, int a, int b, int c) __asm__("__ZN6E1Wrap22font_draw_wrapped_textEPvPcPiiii");
};
