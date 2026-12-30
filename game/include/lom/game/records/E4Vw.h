#pragma once
struct E4Vw {
    virtual void v0();
    virtual void v1();
    virtual void v2(int a);
    char p004[0x1d8 - 4];
    int f1d8;
    char p1dc[0x1e4 - 0x1dc];
    int f1e4; int  f1e8; int  f1ec; int  f1f0;
    char p1f4[0x1fc - 0x1f4];
    int f1fc; int  f200; int  f204; int  f208;
    char p20c[0x202ac - 0x20c];
    char lom_gap_0[40]; void **f202ac;
    char p202b0[0x202c8 - 0x202b0];
    int f202c8;
    int f518b20(E4Rc r) __asm__("__ZN5G11Gr28map_view_count_visible_tilesE5G11Rc");
    int f518540(int a) __asm__("__ZN5G11Dv10div_518540Ei");
    void f518c50(E4Rc r1, E4Rc r2, int z) __asm__("__ZN4E4Vv19map_view_draw_tilesE4E4RqS0_i");
    void f5192b0(E4Rc r) __asm__("__lom_abi_63daab13a4");
    int f5192d0(char k);
    int view_blit_dirty_rects(struct E4Rl *rl);
    int f519480(int mode);
};
