struct __attribute__((aligned(8))) G9Pg {
    char p0[0x4c];
    char lom_gap_0[76]; int cnt;
    char lom_gap_1[4]; char p50[0xc4 - 0x50];
    char lom_gap_2[108]; G9En el[1];
    int army_layout_selection_groups();
    int army_layout_unit_groups();
    int army_unit_group_count();
    int army_unit_index_to_group_position(int key, int *a, int *b, int flag);
    int army_group_position_to_unit_index(int a, int b);
    int f4e7700();
    void f4e7ea0();
};
