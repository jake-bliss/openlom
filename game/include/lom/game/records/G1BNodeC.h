struct G1BNodeC {
    int w[26];   
    int idx;   
    G1BNodeC *next;   

    int event_alarm_node_write(int *a1);
    int event_alarm_node_read(int *a1);
    void * operator_new(unsigned a1);
    void operator_delete(void *a1);
};
