struct G8Ar {
    int cap;
    int cnt;
    G8Qe *data;
    void quest_list_dtor_thunk();
    void quest_list_free();
    int f4c3ce0(int n);
    void quest_list_push(int *s);
    int quest_list_find(int v);
    int * quest_list_at(int i);
    static int __stdcall quest_list_set_status(int i, char c);
    int quest_list_remove(int i);
    int quest_list_read(void *fp);
    int quest_list_write(void *fp);
    void quest_list_enum(unsigned tag, lom_svpay p, GameScript *vm);
};
