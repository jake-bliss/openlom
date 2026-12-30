struct G6Mp {
    G6Ob *o;
    int *map;
    int n;
    unsigned char *imp_seq_get_frame(int idx, int sub, int sub2, int *flip);
    G6Sb *imp_seq_get_direction(int idx, int sub, int *flip);
    G6Rr *imp_seq_get_record(int idx);
    int imp_seq_is_valid(int idx);
    int f49b150(int dst, int src);
    int imp_seq_direction_count(int idx);
};
