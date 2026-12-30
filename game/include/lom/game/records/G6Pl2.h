struct G6Pl2 {
    lom_iptr a0;
    char b[0x1c]; LOM_PAD(20);
    void surface_clear_fields();
    void f495370(lom_iptr a);
    G6Pl2(lom_iptr x);
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *q) { eng_dbg_free(q, eng_dbg_file, 0x3eb, 0); }
char lom_gap_0[28]; };
