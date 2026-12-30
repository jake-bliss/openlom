#pragma once
struct G8Tn {
    void f4bbb70(int *a, int *b) __asm__("__ZN10E2Tn4bbb7023player_find_leader_slotEPiS0_");
    int player_set_heir_as_leader(lom_iptr u, int idx);
    void f4c1060(int *d);
    void f4c10e0();
    void player_enum_heirs(G8Vm *v, unsigned a, int *b);

    int player_highest_keep_level(int *o);
    int player_controls_faith(int k);
    int f4bfd00(int a);
    int f4bfd10(int a);
    int f4bfd20(int a);
    int f4bfd30(int a);
    int player_sum_initiates();

    void f4bee00();
    int player_unit_upkeep(int k);
    
    int player_net_income(int k);
    int f4be140(int k);
    void f4bde30();
    int player_count_parties();
    int player_count_units();
    int f4bd210(void * a);
    int player_set_leader_unit_type(int i);
    void f4bdad0(int *p);
    int *player_resource_ptr(int i, int kind);
    int player_resource_get(int i, int kind, int *o);
    int player_resource_set(int i, int kind, int v);
    void f4bcb00();
    void f4bcb20();
    void f4bcb40(void * a);
    int player_get_contact_count(int i);
    int player_inc_contact_count(int i);
    void f4bc910();
    int player_set_bar_imps(int a, int b);
    void player_enum_historic_events(G8Vm *vm, int a, lom_svpay b);
    void f4bbe50();
    int player_set_flag_imp(int a, lom_iptr b, int c, int d);
    void player_free_historic_events();
    void fx_set_free() __asm__("__ZN6G1DImp11fx_set_freeEv");
    void player_set_controller(int a);
    void f4bbf80(int a, int b, int c);
    int f4bb660();
    void f4bb770();
    unsigned char *f523350(int s) __asm__("__ZN4D2Rl30unit_type_eval_shadow_imp_fileEi");
    int f4bb5a0();
    void f4bb460();
    void f506e30() __asm__("__ZN5G11Ed23army_flag29_scan_506e30Ev");
    void f4bb0c0(int a);
    void f4bb0e0(int a);
    void f4bb140(void * a);
    void f4bb160(int a);
    int player_is_local();
};
