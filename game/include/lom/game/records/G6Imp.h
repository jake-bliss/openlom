struct G6Imp {
    int kind;
    void *p;
    G6Imp();
    ~G6Imp();
    static void *operator new[](__SIZE_TYPE__ n) { return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *q) { if (q) eng_dbg_free(q, eng_dbg_file, 0x3f6, 0); }
    void graphic_slot_release();
    int graphic_bounds(G5Rect *r, int x, int y);
    unsigned f493520();
    void f4935a0(int a);
    int graphic_draw(G6Pl *pl, int x, int y, int a, int b);
};
