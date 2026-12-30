#pragma once
struct G8Cn {
    int f4b8020(int a, int b);
    void net_resync_player_setup();
    int f4b8e80(int *p);
    int net_set_computer_guid(int i, G8Q4 q);
    int net_get_computer_guid(int i, int *o);
    int net_post_set_controller_packet(int a, int b);
    int f4b9210(int *p);
    int net_assign_leader(int a, int b) __asm__("__ZN7G7Slots17net_assign_leaderEii");
    void f4b7f90();
    int f4b6030(int i) __asm__("__lom_abi_c8a3ee830c");
    int net_count_players_with_leader();
    unsigned f4b9870();
};
