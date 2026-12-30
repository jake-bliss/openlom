struct __attribute__((aligned(8))) J2ObN {
    char p[0x19c];
    J2ObN();
    ~J2ObN();
    int map_region_add_adjacency(int a, int b);
    static void *operator new[](__SIZE_TYPE__ n) { return eng_dbg_alloc(lom_sz32_fn(n), str_storm_h_path_lomse, 0x3fa, 0); }
    static void operator delete[](void *p) { eng_dbg_free(p, str_storm_h_path_lomse, 0x3f6, 0); }
char lom_gap_0[12]; };
