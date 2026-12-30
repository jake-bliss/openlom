struct G7Sl {
    int n0, n4, n8, nc, n10;
    int *p14;
    lom_iptr p18;
    G7Sl();
    void lightning_free();
    void lightning_free_bolts();
    void lightning_free_palettes();
    int lightning_alloc_palettes(int n);
    int lightning_alloc_bolts(int n);
    int lightning_add_bolt(G7El *src);
    void f4a2e30();
    void lightning_tick();
};
