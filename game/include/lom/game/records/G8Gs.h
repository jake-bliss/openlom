#pragma once
struct G8Gs : GameState {
    void f461020(int *p) __asm__("__ZN5G3GPl19player_mask_messageEPi");
    void f4b79e0(int id, int v);
    int net_post_assign_leader_packet(int a, int b);
    void player_send_set_name(int i, char *s) __asm__("__lom_abi_f9c4fd2274");
    void net_send_options_packet() __asm__("__ZN5G7GsB23net_send_options_packetEv");
    int net_post_guid_table_packet();
};
