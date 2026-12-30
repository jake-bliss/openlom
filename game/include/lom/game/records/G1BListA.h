struct G1BListA {
    G1BNodeA *head;
    G1BNodeA *pool;
    int cnt;
    int mode;
    G1BNodeA *cur;
    int tick_alarm_list_insert(G1BNodeA *src, int at);
    int tick_alarm_list_cancel(int id);
    G1BNodeA *tick_alarm_node_alloc();
    void tick_alarm_node_recycle(G1BNodeA *n);
    void tick_alarm_list_clear();
    void tick_alarm_list_run(void *vm, unsigned thr, unsigned mask);
    int tick_alarm_list_load(int *fp);
    int tick_alarm_list_save(int *fp);
};
