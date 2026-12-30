struct G5Arr {
    int cap;
    int cnt;
    G5E12 *p;
    int fl;
    int help_panels_allocate(int n);
    void help_panels_add(int a);
    void hotkey_table_free();
    int hotkey_table_alloc(int cnt);
    int hotkey_table_add(G6Hk *k);
    void hotkey_table_remove(int a);
    int hotkey_table_get(G6Hk *out, int key);
    int hotkey_table_run_key(int key);
};
