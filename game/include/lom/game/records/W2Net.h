#pragma once
struct W2Net {
    void net_clear_messages() __asm__("__ZN4G7Rs18net_clear_messagesEv");
    void net_close() __asm__("__ZN4G7Ow9net_closeEv");
    int net_count_players_with_leader() __asm__("__ZN4G8Cn29net_count_players_with_leaderEv");
};
