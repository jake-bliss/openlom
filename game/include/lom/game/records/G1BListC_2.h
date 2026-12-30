struct G1BListC {
    G1BNodeC *head;
    G1BNodeC *pool;
    int cnt;
    int mode;
    unsigned event_alarm_list_insert(G1BNodeC *src, unsigned a, unsigned b, int c, int d);
    int event_alarm_list_cancel(int id);
    int event_alarm_list_find_by_key(int unused, int key);
    G1BNodeC *event_alarm_node_alloc();
    void event_alarm_node_recycle(G1BNodeC *n);
    void event_alarm_list_clear();
    int event_alarm_list_load(int *fp);
    int event_alarm_list_save(int *fp);
};
