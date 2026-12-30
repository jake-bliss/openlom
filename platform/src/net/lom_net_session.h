#pragma once
#include "lom_net_hello.h"
#include "lom_net_scripts.h"
#include "lom_netplay.h"

#include <ctime>
#include <deque>
#include <string>
#include <utility>
#include <vector>

/* Everything one run of the program knows about its online game. */
struct Session {
    const char *trace_dir, *service, *room, *control;
    std::string work;
    int seat;
    bool hosting, reload_test;
    uint32_t term, sent_epoch;
    bool held, greeted, away, returning, tell_address, told_address;
    double reached_at;
    bool matched, refused, resume, confirmed;
    uint64_t match_id;
    /* The match's secret; keyed once known, bound once the guest holds a state under it and a newcomer is no longer given it. */
    uint8_t match_key[KEY], my_nonce[KEY], their_nonce[KEY];
    bool keyed, bound;
    /* Ours alone, kept with the match: the room service moves a seat only for whoever carries it. */
    uint8_t seat_key[KEY];
    bool seat_keyed;
    time_t seat_kept;
    int seat_event;
    uint32_t offered;
    bool move_seat;
    std::string said;
    int people = 1;
    Setup setup;

    int was = -1;
    bool linked, peer, ready, frozen, wanted, sent_by_me, over;
    time_t lost, beat, heard_at;
    bool met;
    uint32_t epoch, good_epoch, kept_seed, kept_hold;
    uint64_t epoch_hash, held_hash;
    std::vector<uint8_t> epoch_state;
    int resends, leaving;
    /* While this player fights, nothing from the network loads, saves, hashes, sends or covers the game; it waits. */
    bool fighting, their_fighting, take_wanted, replaying;
    std::vector<std::pair<int, std::vector<uint8_t>>> waiting;
    time_t checked;
    /* A turn this machine could not write is tried again; nothing else may move the game on meanwhile. */
    bool unsent, disk_warned;
    std::vector<uint8_t> untaken;
    time_t retry_at;
    /* Which turn each once-only warning was last given for. */
    uint32_t too_large_told, late_epoch, late_told;
    time_t late_since;

    /* The match being arranged in the menus, before there is a game on screen. */
    bool lobby, lobby_hosting, started, creating, resuming, from_menu;
    lom_net_seat mine_seat, their_seat;
    std::string code_text, refusal, resume_path;
    uint32_t saved_day;
    uint8_t saved_faith[2], saved_class[2];
    Forces before = { -1, -1, -1 };
    Difference differs;
    std::vector<uint8_t> their_hello;
    std::string pending_script;

    std::deque<std::string> notices;
    double notice_checked;
    bool notice_up, defeated_away;
    uint32_t noticed_epoch;
    std::vector<std::string> noticed, lasting;

    /* Set while the computer's orders for a returned player are still being stopped: when to give up waiting. */
    double hand_back_by, hand_back_checked;
    bool hand_back_told;

    /* This machine's player lost the finished match; the other side was told in the lobby that theirs did. */
    bool lost_match, host_had_lost, guest_had_lost;
};

extern Session session;

bool write_file(const std::string &path, const uint8_t *data, size_t size);
