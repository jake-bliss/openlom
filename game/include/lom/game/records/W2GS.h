#pragma once
struct W2GS {
    void f461ec0() __asm__("__ZN8G3GWorld20sync_first_live_unitEv");
    void f4896c0() __asm__("__ZN6G5GsAP19reserved_ints_clearEv");
    void f484220() __asm__("__ZN5G5GsR24send_game_started_packetEv");
    void net_send_options_packet() __asm__("__ZN5G7GsB23net_send_options_packetEv");
    void f484140() __asm__("__Z27send_start_game_seed_packetv");
    void f4a19c0() __asm__("__ZN4J2Gs7f4a19c0Ev");
    void f48a080(int a) __asm__("__ZN6G5GsAU28player_mark_end_turn_pendingEi");
    int f50b9d0() __asm__("__ZN6G11Pk219combat_get_loser_idEv");
    int f50b9a0() __asm__("__ZN5G11Pk20combat_get_winner_idEv");
    int f484e10() __asm__("__ZN5G5GsZ14game_pause_getEv");
    int f487b10() __asm__("?next_active_487b10@G5GsAH@@QAEXXZ");
    void f45cea0(EngKind3 *b, EngUnit *a, int c) __asm__("__lom_abi_26f332f4dd");
    int f483ba0(int a) __asm__("__ZN5G5GsF30game_view_switch_if_not_combatEi");
    void f483be0(EngUnit *u) __asm__("__ZN5G5GsG17map_delete_entityEP4G5VE");
    void f485c90(char *s) __asm__("__ZN6G5GsAD19scenario_map_changeEPc");
    void f4849a0(char *s) __asm__("__ZN5G5GsV18combat_tileset_setEPc");
};
