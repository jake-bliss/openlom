#pragma once
struct G5Gs : GameState {
    void net_on_add_unit(int *p);
    int send_move_army_packet(int id, int p2, int x, int y, int fl);
    int f480850(void *pkt) __asm__("__lom_abi_513bd4c8f5");
    int f480620(int *p);
    int f480650(int *p);
    int f480680(int *p);
    int net_on_stop_army(int *p);
    int net_on_end_turn(int *p);
    int turn_end_for_player(int pl);
    int f481290() __asm__("__ZN10D3Gs48129027turn_advance_to_next_playerEv");
    int f481510() __asm__("__ZN5G5Gs223time_next_player_481510Ev");
};
