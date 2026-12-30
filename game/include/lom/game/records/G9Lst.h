struct G9Lst {
    int p0;
    char lom_gap_0[4]; int p4;
    EntR **data;
    unsigned char pad00c[12];
    char lom_gap_1[12]; int last;
    char lom_gap_2[4]; unsigned char pad01c[8];
    char lom_gap_3[8]; int first;
    void map_region_enum_cities_list(G9Sc *, unsigned, int *, GameScript *);
};
