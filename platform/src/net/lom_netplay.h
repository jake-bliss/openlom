#pragma once
#include <stdint.h>
#include <string>
#include <vector>

/* What the menu screens ask of the session, and what they read back from it. */
struct lom_net_seat {
    int faith, cls;
    bool ready;
    int level = 1;
};

struct lom_net_view {
    bool from_menu, online, lobby, creating, peer, matched, direct, hosting, held, away, in_game, my_turn, resuming, cut, fighting, their_battle;
    int day, faith_taken;
    lom_net_seat mine, theirs;
    std::string code, refusal;
};

struct lom_net_saved {
    std::string path;
    int my_faith, their_faith, day;
    long long when;
};

lom_net_view lom_netplay_view();
/* A new match, or a kept one when `saved` is not empty. */
bool lom_netplay_host(const std::string &code, const std::string &saved, lom_net_seat mine, bool hide);
bool lom_netplay_join(const std::string &code, lom_net_seat mine, bool hide);
void lom_netplay_choose(lom_net_seat mine);
bool lom_netplay_start();
void lom_netplay_leave(bool tell);
void lom_netplay_take_over();
std::vector<lom_net_saved> lom_netplay_saved();
/* Why a kept match cannot be resumed by this program, or empty. */
std::string lom_netplay_cannot_resume(const std::string &path);
void lom_netplay_delete(const std::string &path);
void lom_netplay_run(const std::string &script);
const std::string &lom_netplay_dir();
void lom_netplay_install_menu();
/* False in a build that has no way to reach the public meeting service. */
bool lom_netplay_available();
/* The menu's side of each pump: whether it is taking typed text, and whether its in-game panel is open. */
bool lom_netmenu_typing();
bool lom_netmenu_panel();
void lom_netmenu_dropped();
void lom_netmenu_step();
