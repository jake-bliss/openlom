struct G1BListB {
    G1BNodeB *head;
    G1BNodeB *pool;
    int cnt;
    int mode;
    G1BNodeB *cur;
    int turn_alarm_list_insert(G1BNodeB *src, int at);
    int turn_alarm_list_cancel(int id);
    G1BNodeB *turn_alarm_node_alloc();
    void turn_alarm_node_recycle(G1BNodeB *n);
    void turn_alarm_list_clear();
    void turn_alarm_list_run(void *vm, int a, int b);
    int turn_alarm_list_load(int *fp);
    int turn_alarm_list_save(int *fp);
};
