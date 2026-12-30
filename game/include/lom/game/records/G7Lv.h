struct G7Lv {
    char *net_option_at(char idx);
    char *net_option_at(int idx);
    int net_options_turn_time_limit_ms();
    void net_option_set_value(char a, char b, int c);
    void net_option_set_min(int idx, char v, int notify);
    void net_option_set_max(int idx, char v, int notify);
    void net_set_scenario_name(char *name);
};
