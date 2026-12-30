struct __attribute__((aligned(8))) G6Sl {
    G6Ev e[20];
    int n;
    G6Sl();
    ~G6Sl();
    int formation_get_point(G6Ev *out, int i);
    void formation_set_points(G6Ev *src, int cnt);
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *q) { eng_dbg_free(q, eng_dbg_file, 0x3eb, 0); }
};
