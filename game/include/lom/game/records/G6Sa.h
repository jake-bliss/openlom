struct G6Sa {
    G6Sl *p[20];
    int n;
    G6Sa();
    ~G6Sa();
    int formation_set_add(G6Ev *src, int cnt);
    int formation_set_is_valid(int i);
};
