struct G8Ar {
    int cap;
    int cnt;
    int *data;
    void quest_list_free();
    void quest_list_dtor_thunk();
    void quest_list_push(int *s);
    int f4c3ce0(int n);
    int quest_list_find(int v);
    int *quest_list_at(int i);
    int quest_list_set_status(int i, char c);
    int quest_list_remove(int i);
    int quest_list_read(void *fp);
    int quest_list_write(void *fp);
    void quest_list_enum(int a0, lom_svpay a1, G8Vm *vm);
};
