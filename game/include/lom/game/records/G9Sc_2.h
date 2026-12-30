struct __attribute__((aligned(8))) G9Sc {
    unsigned char pad00[88];
    char lom_gap_0[8]; int v0[16];
    int v1[16];
    int v2[16];
    int v3[16];
    int v4[16];
    int w198;
    void map_region_clear_strengths();
    void map_region_add_army_strength(char *e);
    void f4c5490(int i);
    static void __stdcall map_region_enum_armies(unsigned tag, int *p3, GameScript *vm);
    static void __stdcall map_region_enum_cities(unsigned tag, int *p3, GameScript *vm);
};
