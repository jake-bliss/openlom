struct G8Qb {
    int a;
    char b;
    G8Qb *quest_state_init();
    G8Qb *quest_state_set(int x, char y);
    void quest_state_set_status(char y);
    char quest_state_get_status();
};
