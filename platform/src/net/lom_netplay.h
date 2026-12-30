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
    bool from_menu, online, lobby, creating, peer, matched, direct, hosting, held, away, in_game, my_turn, resuming, cut, fighting, their_battle, awaiting;
    int day;
    lom_net_seat mine, theirs;
    std::string code, refusal;
    bool host_lost;
    std::vector<std::string> differs;
    bool can_follow, can_update, can_restart;
    std::string summary;
    bool can_look, can_get, updates, originals;
    std::string get, get_name;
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
/* The joining side takes the host's mode and switches for this match and greets again. */
void lom_netplay_follow();
/** Leaves the room set to start next as the host plays; false when nothing needs that. */
bool lom_netplay_match_and_restart();
/* Compares again with what the other computer last said, after something here has changed. */
void lom_netplay_recheck();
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
