struct G6Lst {
    char p0[0x5e4];
    char lom_gap_0[332]; G6Bk bk[10];
    int lst_add_to_group(G6It *item, int idx);
    void lst_find_member(G6It *key, int *pb, int *pp, char *p5, char *p4);
    int lst_remove_member(G6It *key);
    void lst_clear_groups();
    int lst_group_formation_done(int idx);
    int f498830(int idx);
    int f498880(int idx);
    int lst_group_army_count(int idx);
    int lst_enum_group_armies(int idx, int a, lom_svpay b, G6Mq *q);
    int f498aa0(int idx, int k);
    int lst_group_into_formation(int idx, int a, int b, int k, unsigned fl);
};
