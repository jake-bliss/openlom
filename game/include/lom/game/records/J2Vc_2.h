struct J2Vc {
    int a, b, c, d;
    J2Vc();
    ~J2Vc();
    static void *operator new[](__SIZE_TYPE__ n) { return eng_dbg_alloc(lom_sz32_fn(n), str_storm_h_path_lomse, 0x3fa, 0); }
    static void operator delete[](void *p) { eng_dbg_free(p, str_storm_h_path_lomse, 0x3f6, 0); }
};
