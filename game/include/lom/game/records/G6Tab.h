struct G6Tab {
    int n, cur;
    G6Hk *v;
    int fl;
    G6Tab();
    void hotkey_table_free();
    int hotkey_table_alloc(int cnt);
    int hotkey_table_add(G6Hk *k);
    void hotkey_table_remove(int key);
    int hotkey_table_get(G6Hk *out, int key);
    int hotkey_table_run_key(int key);
};
