struct G6Pl4 {
    G6Pl *a;
    int b, c, d, e;
    int doodad_is_valid();
    void doodad_clamp_rect();
    G6Pl4(G6Pl *a_, int b_, int c_, int d_, int e_) { g_58364c += 0x14; a = a_; b = b_; c = c_; d = d_; e = e_; }
    ~G6Pl4() { g_58364c -= 0x14; }
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *q) { eng_dbg_free(q, eng_dbg_file, 0x3eb, 0); }
};
struct G6Pl8 {
    lom_iptr a; int b, c, d, e;
    G6Pl8(lom_iptr a_, int b_, int c_, int d_, int e_) { a = a_; b = b_; c = c_; d = d_; e = e_; }
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *q) { eng_dbg_free(q, eng_dbg_file, 0x3eb, 0); }
};
