struct G6Gs {
    char p0[0x684];
    char lom_gap_0[228]; G6Dds *s[1];
    char p688[0x6d0 - 0x688];
    char lom_gap_1[16]; unsigned short *cache;
    int cap; int  used;
    unsigned short *gfx_find_or_add_palette(unsigned char *rgb, void *u);
    int gfx_fit_surface(int idx, int a, int b, int c);
    int display_create_offscreen_surface(int idx, int a, int b, int c);
};
