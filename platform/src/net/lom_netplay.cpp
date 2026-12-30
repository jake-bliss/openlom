#include "lom_net_hello.h"
#include "lom_net_scripts.h"
#include "lom_net_session.h"
#include "lom_net_state.h"
#include "lom_net_transport.h"
#include "lom_net_wire.h"
#include "lom_netplay.h"
#include "lom_state_check.h"
#include "lom_platform.h"
#include "lom_version.h"

#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_video.h>
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <random>
#include <string>
#include <unistd.h>
#include <vector>

extern int (*lom_net_hook_ref)(unsigned) __asm__("_lom_net_hook");

extern "C" char g_5aa12c[], g_5a7d90[];
extern "C" int g_573428, net_tick;
extern "C" int g_5a8078[], local_player_record_index;
extern "C" unsigned *lom_holdrand_ptr(void);

int lom_e_save(void *self, const char *path) __asm__("__ZN4E2Sv9save_gameEPKc");
int lom_e_load(void *self, const char *path) __asm__("__ZN10J1Ld48312019load_game_from_fileEl");
int lom_e_sel_player(void *self, int player, int force) __asm__("__ZN4D2Gn10sel_playerEii");
extern "C" char g_584ae8x[];
extern "C" char net_packet_queue[];
int lom_e_ring_head(void *ring) __asm__("__ZN6G12Set7f5262b0Ev");
char *lom_e_ring_next(void *ring, int *at) __asm__("__ZN6G9Ring20ring_queue_iter_nextEPi");
void lom_e_leader(void *player, int *army, int *unit) __asm__("__ZN10E2Tn4bbb7023player_find_leader_slotEPiS0_");
void lom_e_restart_brain(void *brain) __asm__("__ZN4G11M14clear6c_51bc00Ev");
struct GameScript;
void op_numcomputers(GameScript *vm);
/* The engine's table of script operators: pairs of name and function pointers. */
extern "C" char lom_data0[], g_56ab14[];
extern "C" void *network_session;

Session session;

bool write_file(const std::string &path, const uint8_t *data, size_t size)
{
    FILE *f = std::fopen(path.c_str(), "wb");
    if (!f)
        return false;
    bool ok = std::fwrite(data, 1, size, f) == size;
    return std::fclose(f) == 0 && ok;
}

namespace {
enum { PLAYERS = 32256, STRIDE = 8384, FLAGS = 5920, BRAIN = 8008, FLAG_ACTIVE = 1, FLAG_COMPUTER = 2 };
enum { MAX_RESEND = 2 };
enum { MATCH_HEAD = 132 };
/* In place of a hash in an acknowledgement, for a turn that will never be taken. */
enum : uint64_t { REFUSED = 0, TOO_LARGE = 1 };
enum { CODE_SIZE = 8 };
const uint32_t MATCH_MAGIC = 0x4d4d4f4cu;
enum { BEAT = 3, HOST_PATIENCE = 15, GUEST_PATIENCE = 25, CONFIRM_PATIENCE = 120 };

#ifdef LOM_RTC
const lom_net_transport &net = lom_net_rtc;
#else
const lom_net_transport &net = lom_net_ws;
#endif
enum { RETRY_SAVE = 5 };
enum { HAND_BACK_LIMIT_MS = 10000, HAND_BACK_CHECK_MS = 100 };
enum { MESSAGE_TYPE = 4, MESSAGE_STOP_ARMY = 0x10 };

int cur_player() { return *reinterpret_cast<const int *>(g_5aa12c + 166400); }
int day() { return *reinterpret_cast<const int *>(g_5aa12c + 32140); }
/** A save taken in from any other screen keeps that screen's state, so the two games would differ. */
bool on_adventure_map() { return g_5a8078[local_player_record_index << 8] == 2; }
/* The field the script operator incombat reads, without running a script inside a battle. */
bool battle_on() { return reinterpret_cast<const int *>(g_5a7d90)[(local_player_record_index << 8) + 0x2e8 / 4] == 3; }
int &paused() { return *reinterpret_cast<int *>(g_5aa12c + 32248); }
int &local_player() { return *reinterpret_cast<int *>(g_5a7d90); }
/** The player the screen and input belong to, which a two-people-at-one-machine hand-over changes. */
int current_user() { return reinterpret_cast<const int *>(g_5a7d90)[local_player_record_index << 8]; }
bool mine(int player) { return session.hosting ? player != 1 - session.seat : player == session.seat; }

int &flags(int player) { return *reinterpret_cast<int *>(g_5aa12c + PLAYERS + (player & 15) * STRIDE + FLAGS); }
bool person(int player) { return !(flags(player) & FLAG_COMPUTER); }
bool active(int player) { return flags(player) & FLAG_ACTIVE; }


void create_game();

void random_bytes(uint8_t *to)
{
    std::random_device r;
    for (int i = 0; i < KEY; i += 4) {
        unsigned v = r();
        std::memcpy(to + i, &v, 4);
    }
}

bool read_file(const std::string &path, std::vector<uint8_t> &to)
{
    FILE *f = std::fopen(path.c_str(), "rb");
    if (!f)
        return false;
    uint8_t buf[65536];
    to.clear();
    for (size_t n; (n = std::fread(buf, 1, sizeof buf, f)) > 0;)
        to.insert(to.end(), buf, buf + n);
    std::fclose(f);
    return !to.empty();
}

/** Hashes a save with the never-initialised ends of the LS_MULT player names blanked. */
uint64_t hash_save(std::vector<uint8_t> s)
{
    size_t mult = 0, next = s.size();
    for (size_t i = 0; i + 8 <= s.size(); i++) {
        if (std::memcmp(&s[i], "LS_", 3) != 0 || s[i + 7] != 0)
            continue;
        if (std::memcmp(&s[i], "LS_MULT", 8) == 0)
            mult = i + 8;
        else if (mult && i >= mult) {
            next = i;
            break;
        }
    }
    if (mult && next - mult >= 576)
        for (size_t rec = next - 576; rec < next; rec += 36) {
            size_t i = rec + 4;
            while (i < rec + 36 && s[i])
                i++;
            std::memset(&s[i], 0, rec + 36 - i);
        }
    uint64_t h = 1469598103934665603ull;
    for (uint8_t b : s)
        h = (h ^ b) * 1099511628211ull;
    return h;
}


/** A player is out when switched off, or when their leader is gone and no heir took over (the engine leaves them on). */
bool defeated(int player)
{
    int army = -1, unit = -1;
    if (active(player))
        lom_e_leader(g_5aa12c + PLAYERS + player * STRIDE, &army, &unit);
    return army == -1 && !in_battle();
}

/** A load relinks each alarm list back to front; turning it round again keeps the order alarms fire in. */
void restore_alarm_order()
{
    /* Head offset in the game, next offset in a node: tick, turn, event, move, discover and champion brain lists. */
    const int lists[][2] = { { 31312, 80 }, { 31344, 88 }, { 31376, 112 }, { 31400, 128 }, { 31424, 128 }, { 31448, 88 } };
    for (const auto &l : lists) {
        char **head = reinterpret_cast<char **>(g_5aa12c + l[0]), *done = nullptr;
        for (char *n = *head, *next; n; n = next) {
            next = *reinterpret_cast<char **>(n + l[1]);
            *reinterpret_cast<char **>(n + l[1]) = done;
            done = n;
        }
        *head = done;
    }
}

/** Every machine saves as if it were seat 0, so that equal games give equal bytes. */
bool save_to(const std::string &path, std::vector<uint8_t> &s)
{
    int was_paused = paused(), was_player = local_player();
    paused() = 0;
    local_player() = 0;
    bool ok = lom_e_save(g_5aa12c, path.c_str()) && read_file(path, s);
    paused() = was_paused;
    local_player() = was_player;
    return ok;
}

/** A turn as it is kept on disk, field for field in file order. */
/* A kept match outlives the greeting protocol, so it is numbered on its own. */
constexpr uint32_t KEPT_FORMAT = 6;

struct KeptMatch {
    uint64_t match_id;
    uint8_t seat, hosting;
    uint32_t term, epoch, seed, hold;
    uint64_t epoch_hash;
    uint8_t confirmed;
    uint32_t day;
    uint8_t faith[2], cls[2], version[VERSION_FIELD];
    uint64_t when;
    uint8_t key[KEY], bound, seat_key[KEY], code[CODE_SIZE];
    std::vector<uint8_t> state;
};

std::vector<uint8_t> kept_bytes(const KeptMatch &k)
{
    std::vector<uint8_t> m;
    put32(m, MATCH_MAGIC);
    put32(m, KEPT_FORMAT);
    put64(m, k.match_id);
    m.push_back(k.seat);
    m.push_back(k.hosting);
    put32(m, k.term);
    put32(m, k.epoch);
    put32(m, k.seed);
    put32(m, k.hold);
    put64(m, k.epoch_hash);
    m.push_back(k.confirmed);
    put32(m, k.day);
    m.insert(m.end(), k.faith, k.faith + 2);
    m.insert(m.end(), k.cls, k.cls + 2);
    m.insert(m.end(), k.version, k.version + VERSION_FIELD);
    put64(m, k.when);
    m.insert(m.end(), k.key, k.key + KEY);
    m.push_back(k.bound);
    m.insert(m.end(), k.seat_key, k.seat_key + KEY);
    m.insert(m.end(), k.code, k.code + CODE_SIZE);
    put64(m, k.state.size());
    m.insert(m.end(), k.state.begin(), k.state.end());
    return m;
}

bool parse_kept(const std::vector<uint8_t> &m, KeptMatch &k)
{
    if (m.size() < MATCH_HEAD)
        return false;
    const uint8_t *p = m.data();
    auto u8 = [&] { return *p++; };
    auto u32 = [&] { uint32_t v = get32(p); p += 4; return v; };
    auto u64 = [&] { uint64_t v = get64(p); p += 8; return v; };
    auto take = [&](uint8_t *to, size_t n) { std::memcpy(to, p, n); p += n; };
    if (u32() != MATCH_MAGIC || u32() != KEPT_FORMAT)
        return false;
    k.match_id = u64();
    k.seat = u8();
    k.hosting = u8();
    k.term = u32();
    k.epoch = u32();
    k.seed = u32();
    k.hold = u32();
    k.epoch_hash = u64();
    k.confirmed = u8();
    k.day = u32();
    take(k.faith, 2);
    take(k.cls, 2);
    take(k.version, VERSION_FIELD);
    k.when = u64();
    take(k.key, KEY);
    k.bound = u8();
    take(k.seat_key, KEY);
    take(k.code, CODE_SIZE);
    if (k.seat > 1 || u64() != m.size() - MATCH_HEAD)
        return false;
    k.state.assign(p, m.data() + m.size());
    return true;
}

bool read_kept(const std::string &path, KeptMatch &k)
{
    std::vector<uint8_t> m;
    return read_file(path, m) && parse_kept(m, k);
}

void take_seat_key(const KeptMatch &k)
{
    std::memcpy(session.seat_key, k.seat_key, KEY);
    session.seat_keyed = true;
}

std::string match_path()
{
    char name[48];
    std::snprintf(name, sizeof name, "/match-%016llx.dat", (unsigned long long)session.match_id);
    return session.work + name;
}

/** What a later run needs to take the match up again; renamed into place so a crash leaves the previous turn. */
bool keep_match()
{
    if (session.over || !session.epoch || session.epoch_state.empty())
        return false;
    KeptMatch k = {};
    k.match_id = session.match_id;
    k.seat = uint8_t(session.seat);
    k.hosting = uint8_t(session.hosting);
    k.term = session.term;
    k.epoch = session.epoch;
    k.seed = session.kept_seed;
    k.hold = session.kept_hold;
    k.epoch_hash = session.epoch_hash;
    k.confirmed = uint8_t(session.confirmed);
    k.day = uint32_t(day());
    std::memcpy(k.faith, session.saved_faith, 2);
    std::memcpy(k.cls, session.saved_class, 2);
    std::memcpy(k.version, session.setup.version, VERSION_FIELD);
    k.when = uint64_t(std::time(nullptr));
    std::memcpy(k.key, session.match_key, KEY);
    k.bound = uint8_t(session.bound);
    std::memcpy(k.seat_key, session.seat_key, KEY);
    if (session.room)
        std::memcpy(k.code, session.room, strnlen(session.room, CODE_SIZE));
    k.state = session.epoch_state;
    std::vector<uint8_t> m = kept_bytes(k);
    std::string part = match_path() + ".part";
    static bool warned;
    bool kept = write_file(part, m.data(), m.size()) && SDL_RenamePath(part.c_str(), match_path().c_str());
    if (!kept) {
        SAY("could not keep the match");
        if (!warned)
            message_box("This match could not be saved on this computer, so you may not be able to resume it.", true);
    }
    warned = !kept;
    return kept;
}

uint64_t hash_game()
{
    std::vector<uint8_t> s;
    return save_to(session.work + "/netcheck.sav", s) ? hash_save(std::move(s)) : 0;
}

/** A state another computer made is checked as a file before the loader sees it: 1 safe, 0 refused, -1 not written. */
int vet_state(const std::vector<uint8_t> &s)
{
    std::string path = session.work + "/netincoming.sav";
    char why[160] = "";
    if (!write_file(path, s.data(), s.size()))
        return -1;
    int safe = lom_state_vet_match(path.c_str(), why, sizeof why);
    std::remove(path.c_str());
    if (!safe)
        SAY("refused a state: %s", why);
    return safe ? 1 : 0;
}

bool load_bytes(const std::vector<uint8_t> &s)
{
    std::string path = session.work + "/netstate.sav";
    if (!write_file(path, s.data(), s.size()))
        return false;
    paused() = 0;
    double start = now_ms();
    bool ok = lom_e_load(g_5aa12c, path.c_str()) != 0;
    lom_netmenu_dropped();
    SAY("load took %.1f ms", now_ms() - start);
    if (session.service) {
        local_player() = session.seat;
        if (ok)
            restore_alarm_order();
    }
    return ok;
}

/** Points the screen at this machine's own player, which changes saved view fields, so drift is judged afterwards. */
/** A loaded state does not redraw the side panel; the game's own turn button routine does. */
void refresh_hud()
{
    run_script("currentplayer set_turn_button_image currentuser predictresourcesifneeded\n");
    run_script("displayresources\n"
               "scrolling_panel_dict begin {currentturn}build_statement turnstring exch strcpy rightsystemdialog refreshdialog end scrollpanel refreshdialog\n");
}

void call_the_player()
{
    int count = 0;
    SDL_Window **open = SDL_GetWindows(&count);
    if (open && count && !(SDL_GetWindowFlags(open[0]) & SDL_WINDOW_INPUT_FOCUS))
        SDL_FlashWindow(open[0], SDL_FLASH_UNTIL_FOCUSED);
    SDL_free(open);
}

void show_own_view()
{
    lom_e_sel_player(g_584ae8x, session.seat, 1);
    set_battle_rule();
    set_barter_rule();
    session.was = cur_player();
    /* Selecting is what redraws the party panel; without it the other side's army stays on screen. */
    if (person(session.seat))
        run_script("nextarmy\n");
    refresh_hud();
    session.held_hash = hash_game();
}

/** The count taken when this player last had the game, kept on disk so that leaving and coming back does not lose it. */
std::string count_path()
{
    char name[48];
    std::snprintf(name, sizeof name, "/own-%016llx.dat", (unsigned long long)session.match_id);
    return session.work + name;
}

void remember_forces()
{
    session.before = count_forces(session.seat);
    SAY("own forces: %d parties %d units %d cities", session.before.parties, session.before.units, session.before.cities);
    std::vector<uint8_t> m;
    put32(m, session.epoch);
    put32(m, uint32_t(session.before.parties));
    put32(m, uint32_t(session.before.units));
    put32(m, uint32_t(session.before.cities));
    write_file(count_path(), m.data(), m.size());
}

/** A count taken later than the state now loaded says nothing about it. */
bool recall_forces()
{
    std::vector<uint8_t> m;
    if (!read_file(count_path(), m) || m.size() != 16 || get32(m.data()) > session.epoch)
        return false;
    session.before = { int(get32(m.data() + 4)), int(get32(m.data() + 8)), int(get32(m.data() + 12)) };
    return true;
}

void forget_forces()
{
    session.before = { -1, -1, -1 };
    std::remove(count_path().c_str());
}

std::string brains_path()
{
    std::string path = count_path();
    return path.replace(path.rfind("own-"), 4, "brains-");
}

/** Brains a player's units already had, noted before the computer takes their side; a second takeover keeps the first note. */
void note_brains(int player)
{
    /* An empty note is still a note: it says the player had no brains of their own. */
    if (SDL_GetPathInfo(brains_path().c_str(), nullptr))
        return;
    std::vector<uint8_t> m;
    for (int id : brained_units(player))
        put32(m, uint32_t(id));
    write_file(brains_path(), m.data(), m.size());
}

void take_back(int player)
{
    std::vector<uint8_t> m;
    read_file(brains_path(), m);
    std::vector<int> keep;
    for (size_t at = 0; at + 4 <= m.size(); at += 4)
        keep.push_back(int(get32(m.data() + at)));
    hand_back_side(player, keep);
    int left = listed_brains(player), expected = int(brained_units(player).size());
    set_battle_rule();
    SAY("hand-back: %d brains left, %d of them the player's own, %d unreached", left, int(keep.size()), left - expected);
}

/** A match between two people ends when either is defeated; the loser's machine says so if the winner cannot see it. */
static void show_own_rules()
{
    run_script("/openlom_mods knownanywhere?{openlom_mods begin \"openlom/net-own.gs\"fileexists pop \"openlom/screen.gs\"run end}if\n");
}

void end_match(bool won, bool tell_other)
{
    if (session.over)
        return;
    session.over = true;
    session.lost_match = !won;
    std::remove(match_path().c_str());
    forget_forces();
    std::remove(brains_path().c_str());
    if (tell_other)
        net.send(LOM_NET_DEFEATED, nullptr, 0);
    session.frozen = false;
    if (!session.hosting || !won)
        paused() = 1;
    message_box(won ? "The other player has been defeated. You have won." : "You have been defeated.", true);
}

std::string counted(int n, const char *one, const char *many)
{
    return std::to_string(n > 0 ? n : 0) + " " + (n == 1 ? one : many);
}

void tell_news()
{
    if (session.over)
        return;
    if (defeated(session.seat)) {
        end_match(false, true);
    } else if (defeated(1 - session.seat)) {
        end_match(true, false);
    } else if (session.before.parties >= 0 && cur_player() == session.seat) {
        Forces now = count_forces(session.seat);
        int parties = session.before.parties - now.parties, units = session.before.units - now.units,
            cities = session.before.cities - now.cities;
        std::vector<std::string> lost;
        if (units > 0)
            lost.push_back(counted(units, "unit", "units"));
        if (parties > 0)
            lost.push_back(counted(parties, "party", "parties"));
        if (cities > 0)
            lost.push_back(counted(cities, "city", "cities"));
        if (units > 0 || cities > 0) {
            std::string all = lost[0];
            for (size_t i = 1; i < lost.size(); i++)
                all += (i + 1 == lost.size() ? " and " : ", ") + lost[i];
            message_box("While you waited you lost " + all + ".");
        }
        forget_forces();
    }
    session.held_hash = hash_game();
}

void freeze(bool on)
{
    session.frozen = on;
    paused() = on || session.held;
}

/** A host that cannot hear the other player stops, so a player who takes over is never a second host. */
void hold(bool on)
{
    if (session.held == on)
        return;
    session.held = on;
    paused() = session.frozen || session.held;
    SAY("%s", on ? "waiting for the other player" : "the other player is back");
}

void ack_state(uint64_t h);

void send_state()
{
    std::vector<uint8_t> m = state_bytes(session.match_key, { session.epoch, session.kept_seed, session.kept_hold, session.term, session.epoch_hash, session.offered }, session.epoch_state);
    if (m.size() > LOM_NET_MAX_PAYLOAD) {
        if (session.too_large_told != session.epoch) {
            session.too_large_told = session.epoch;
            SAY("state %u is too large to send (%zu bytes)", session.epoch, m.size());
            ack_state(TOO_LARGE);
            message_box("Your turn is too large to send, so the match cannot go on. The last turn you both had is kept.", true);
        }
        return;
    }
    if (!net.send(LOM_NET_STATE, m.data(), m.size()))
        SAY("state %u too large or link lost (%zu bytes)", session.epoch, m.size());
    else
        session.sent_epoch = session.epoch;
}

/** Saves, then loads its own save, so sender and receivers are each exactly one load from the bytes sent. */
void disk_trouble(const std::string &notice)
{
    session.retry_at = std::time(nullptr) + RETRY_SAVE;
    if (!session.disk_warned) {
        session.disk_warned = true;
        message_box(notice, true);
    }
}

void publish()
{
    if (!mine(cur_player()) && !defeated(session.seat))
        remember_forces();
    if (!session.unsent)
        session.offered = take_offers();
    uint32_t seed = g_573428, hold = *lom_holdrand_ptr();
    double start = now_ms();
    std::vector<uint8_t> s;
    bool saved = save_to(session.work + "/netstate.sav", s);
    if (saved)
        SAY("save took %.1f ms", now_ms() - start);
    if (!saved || !load_bytes(s)) {
        SAY("could not %s", saved ? "load our own state" : "take a state");
        session.unsent = true;
        freeze(true);
        disk_trouble("Your turn could not be saved, so it has not been sent yet. Check the free space on this computer. openlom keeps trying.");
        return;
    }
    session.epoch_state = std::move(s);
    session.unsent = session.disk_warned = false;
    g_573428 = session.kept_seed = seed;
    *lom_holdrand_ptr() = session.kept_hold = hold;
    session.epoch++;
    session.epoch_hash = hash_game();
    session.resends = 0;
    session.sent_by_me = true;
    show_own_view();
    freeze(!mine(cur_player()));
    SAY("publish epoch %u day %d player %d size %zu hash %016llx", session.epoch, day(), cur_player(), session.epoch_state.size(),
        (unsigned long long)session.epoch_hash);
    session.confirmed = false;
    /* A turn too large to send must not replace the last one both players have. */
    /* The note goes only once a kept match without the computer on that side has replaced the last one. */
    if (STATE_HEAD + session.epoch_state.size() + MAC <= LOM_NET_MAX_PAYLOAD && keep_match() && !session.away && !session.hand_back_by)
        std::remove(brains_path().c_str());
    send_state();
    if (defeated(1 - session.seat))
        tell_news();
}

void ack_state(uint64_t h)
{
    std::vector<uint8_t> m;
    put32(m, session.epoch);
    put64(m, h);
    net.send(LOM_NET_ACK, m.data(), m.size());
}

void apply_state(const uint8_t *p, size_t size)
{
    if (!state_framed(p, size)) {
        SAY("refused a state: bad header");
        return;
    }
    size -= MAC;
    if (!session.keyed || !state_signed(session.match_key, p, size)) {
        SAY("refused a state: not signed with this match's key");
        return;
    }
    const StateHead head = read_state_head(p);
    uint32_t e = head.epoch;
    if (head.term != session.term) {
        SAY("refused a state: from term %u (mine %u)", head.term, session.term);
        return;
    }
    if (session.hosting ? (!session.frozen || e != session.epoch + 1) : (e < session.epoch)) {
        SAY("refused a state: epoch %u out of turn (mine %u)", e, session.epoch);
        return;
    }
    if (!session.hosting && e && e == session.epoch && e == session.good_epoch) {
        ack_state(session.epoch_hash);
        return;
    }
    std::vector<uint8_t> s(p + STATE_HEAD, p + size);
    int safe = vet_state(s);
    if (!safe) {
        std::vector<uint8_t> no;
        put32(no, e);
        put64(no, REFUSED);
        net.send(LOM_NET_ACK, no.data(), no.size());
        message_box("The other player's turn was refused, because it is damaged. You can leave and resume the match later.");
        return;
    }
    if (safe < 0 || !load_bytes(s)) {
        SAY("refused a state: would not load");
        session.untaken.assign(p, p + size + MAC);
        disk_trouble("The other player's turn arrived but could not be opened. Check the free space on this computer. openlom keeps trying.");
        return;
    }
    g_573428 = int(session.kept_seed = head.seed);
    *lom_holdrand_ptr() = session.kept_hold = head.hold;
    session.epoch = e;
    session.sent_by_me = false;
    session.epoch_hash = head.hash;
    uint32_t their_offers = head.offered;
    session.epoch_state = std::move(s);
    session.unsent = session.disk_warned = false;
    session.untaken.clear();
    session.bound = true;
    session.ready = true;
    uint64_t h = hash_game();
    show_own_view();
    freeze(!mine(cur_player()));
    SAY("applied epoch %u day %d player %d hash %016llx %s", session.epoch, day(), cur_player(), (unsigned long long)h,
        h == session.epoch_hash ? "equal" : "MISMATCH");
    ack_state(h);
    if (h != session.epoch_hash) {
        std::vector<uint8_t> again;
        put32(again, session.epoch);
        if (session.resends++ < MAX_RESEND)
            net.send(LOM_NET_RESEND, again.data(), again.size());
        return;
    }
    session.good_epoch = session.epoch;
    session.confirmed = true;
    keep_match();
    if (session.before.parties < 0 && !recall_forces() && !mine(cur_player()))
        remember_forces();
    tell_news();
    if (their_offers && !session.over)
        message_box("While you waited another lord came to deal with you. Nothing was agreed.");
}

void set_computer(int player, bool computer)
{
    std::string p = std::to_string(player);
    if (!computer) {
        take_back(player);
        return;
    }
    note_brains(player);
    run_script(p + " 1 setplayeraistatus turnaidict begin " + p + " dup attach_turnai_brain attach_playbook end\n");
    if (cur_player() == player)
        lom_e_restart_brain(g_5aa12c + PLAYERS + player * STRIDE + BRAIN);
}

/** A stop order is a game message, so it counts once none is queued and every army is where it was going. */
bool orders_gone(int player)
{
    int at = lom_e_ring_head(net_packet_queue);
    while (const char *m = lom_e_ring_next(net_packet_queue, &at))
        if (m[MESSAGE_TYPE] == MESSAGE_STOP_ARMY)
            return false;
    int moving = script_count("0 " + std::to_string(player) +
                              " {dup ARMY_DESTINATION getarmydata exch ARMY_LOCATION getarmydata ne{1 add}if} enumallplayerarmies");
    set_battle_rule();
    return moving == 0;
}

/** The returned player is sent nothing until the computer's orders are gone here. */
void hand_back()
{
    double now = now_ms();
    if (now - session.hand_back_checked < HAND_BACK_CHECK_MS)
        return;
    session.hand_back_checked = now;
    if (orders_gone(1 - session.seat)) {
        session.hand_back_by = 0;
        publish();
        return;
    }
    if (now < session.hand_back_by)
        return;
    SAY("the computer's orders are still standing; the game is not sent yet");
    set_computer(1 - session.seat, false);
    session.hand_back_by = now + HAND_BACK_LIMIT_MS;
    if (!session.hand_back_told) {
        session.hand_back_told = true;
        message_box("The computer's orders could not be stopped yet, so your friend has not been sent the game. If this stays, leave the game and resume it.");
    }
}

/**
 * The computer takes the other side and the match stays open: they get the side back if they join again. A guest
 * doing this becomes the host under a new term.
 */
bool carry_on(const char *notice)
{
    if (!session.hosting) {
        if (!load_bytes(session.epoch_state)) {
            SAY("could not load the last state");
            return false;
        }
        session.hosting = true;
        session.term++;
    }
    session.sent_by_me = session.returning = session.held = session.unsent = false;
    session.hand_back_by = 0;
    session.untaken.clear();
    session.leaving = 0;
    forget_forces();
    if (!session.away)
        set_computer(1 - session.seat, true);
    session.away = true;
    freeze(false);
    show_own_view();
    keep_match();
    message_box(notice, true);
    return true;
}

/** By hand: on the guest once the host is gone, on the host once the guest is. */
void take_over()
{
    if (session.fighting) {
        session.take_wanted = true;
        return;
    }
    if (session.peer || session.over || session.away || session.epoch_state.empty()) {
        SAY("cannot take over%s", session.peer ? " while the other player is connected" : "");
        return;
    }
    if (!session.hosting) {
        if (carry_on("The host has gone. You are now the host, and the computer plays for them until they return."))
            SAY("host now, term %u", session.term);
    } else {
        SAY("the computer plays for the other player");
        carry_on("The computer now plays for the other player until they return.");
    }
}

/** A newer host exists: drop this one's game, which may have moves they never saw, and take theirs. */
void demote()
{
    session.hosting = false;
    session.held = false;
    session.epoch = session.sent_epoch = session.good_epoch = 0;
    session.epoch_state.clear();
    session.sent_by_me = session.away = session.returning = false;
    session.hand_back_by = 0;
    session.leaving = 0;
    forget_forces();
    std::remove(brains_path().c_str());
    if (session.ready)
        freeze(true);
    SAY("the other machine is the host now; joining as a guest");
}

void greet(bool ask)
{
    Hello h = {};
    h.term = session.term;
    h.epoch = session.epoch;
    h.flags = uint8_t(session.hosting | session.ready << 1 | session.away << 2 | session.fighting << 3 |
                      (session.hosting && session.over && session.lost_match) << 4 |
                      (session.hosting && session.over && !session.lost_match) << 5);
    h.ask = ask;
    h.match_id = session.match_id;
    h.faith = uint8_t(session.mine_seat.faith);
    h.cls_level = uint8_t(session.mine_seat.cls | session.mine_seat.level << 4);
    h.lobby = uint8_t(session.mine_seat.ready | session.started << 1 | session.resuming << 2);
    h.seat = uint8_t(session.seat);
    if (session.hosting && !session.keyed) {
        random_bytes(session.match_key);
        session.keyed = true;
    }
    if (!(session.my_nonce[0] | session.my_nonce[1] | session.my_nonce[2] | session.my_nonce[3]))
        random_bytes(session.my_nonce);
    std::memcpy(h.nonce, session.my_nonce, KEY);
    std::memcpy(h.heard, session.their_nonce, KEY);
    if (session.keyed)
        proof(session.match_key, session.seat, session.their_nonce, session.my_nonce, h.proof);
    h.give = session.hosting && !session.bound;
    if (h.give)
        std::memcpy(h.key, session.match_key, KEY);
    std::vector<uint8_t> m = hello_bytes(session.setup, h);
    net.send(LOM_NET_HELLO, m.data(), m.size());
}

/** Names this install to the room service, so that reconnecting does not look like a second player. */
const char *seat_token()
{
    static std::string token;
    if (token.empty()) {
        std::string path = session.work + "/netseat.dat";
        std::vector<uint8_t> s;
        if (read_file(path, s) && s.size() == 16 && std::all_of(s.begin(), s.end(), [](uint8_t c) { return std::strchr("0123456789abcdef", c) && c; })) {
            token.assign(s.begin(), s.end());
        } else {
            std::random_device r;
            char made[17];
            std::snprintf(made, sizeof made, "%08x%08x", unsigned(r()), unsigned(r()));
            token = made;
            write_file(path, reinterpret_cast<const uint8_t *>(made), 16);
        }
    }
    return token.c_str();
}

/** Lets go of the game for good, leaving it playable as a single player's. */
void stop_online()
{
    session.service = nullptr;
    session.held = false;
    freeze(false);
}

/** Only someone already in this match is offered the seat; anyone else is just refused. */
void seat_lost(int why)
{
    net.close();
    session.linked = session.peer = session.greeted = false;
    if (session.over)
        return;
    if (session.lobby && !session.lobby_hosting && why == LOM_NET_SEAT_TAKEN && session.seat == 1) {
        session.seat = 0;
        session.hosting = false;
        session.lost = 0;
        return;
    }
    if (session.lobby) {
        lom_netplay_leave(false);
        session.refusal = "someone is already playing that side of this match";
        return;
    }
    bool was_frozen = session.frozen, was_held = session.held;
    session.held = false;
    freeze(false);
    if (why == LOM_NET_SEAT_TAKEN && session.epoch && !session.move_seat) {
        SAY("seat taken; asking whether to move it here");
        run_script("\"Your side of this match is being played on another computer. Move it to this one?\" "
                   "storydict begin {open_diplomatic_confirmation_dialog}exec end {1}{0}ifelse setautocalcshouldbeusedproc\n");
        const ScriptSlot &v = lom_autocalc_should_proc;
        bool yes = (v.tag & 0xff) == 1 ? v.i == 1 : (v.tag & 0xff) == 2 && (v.i >> 8) == 1;
        set_battle_rule();
        if (yes) {
            SAY("moving the seat here");
            session.move_seat = true;
            session.lost = 0;
            freeze(was_frozen);
            hold(was_held);
            return;
        }
        stop_online();
    } else {
        stop_online();
        message_box(why == LOM_NET_SEAT_MOVED
                        ? "Your side of this match was moved to another computer. This one is no longer connected."
                        : "Someone is already playing that side of this match.");
    }
    SAY("seat lost (%d); no longer connected", why);
}

/** Says why once. A guest then leaves its own game alone; a host goes on waiting for a player who matches. */
void refuse(const std::string &why)
{
    session.matched = false;
    if (session.said == why)
        return;
    session.said = why;
    SAY("refused the other player: %s", why.c_str());
    if (!session.hosting) {
        session.refused = true;
        freeze(false);
    }
    session.refusal = why;
    if (!session.lobby)
        message_box("You cannot play together. " + why + " Resume the match when both games agree.", false, "refused");
}

/** A guest who took over holds a later copy than the game that ended, and that copy stays. */
static void drop_ended_match(uint32_t ended_term)
{
    KeptMatch k;
    if (!read_kept(match_path(), k) || k.term <= ended_term)
        std::remove(match_path().c_str());
}

/** A guest rejoining a match it has a copy of proves itself with that copy's key. */
void take_kept_key()
{
    KeptMatch k;
    if (session.match_id && read_kept(match_path(), k)) {
        std::memcpy(session.match_key, k.key, KEY);
        session.keyed = true;
        take_seat_key(k);
    }
}

void heard_hello(const uint8_t *p, size_t size)
{
    session.their_hello.assign(p, p + size);
    Difference differs = difference(session.setup, session.match_id, p, size, session.hosting);
    std::string why = differs.text();
    if (!why.empty()) {
        session.differs = differs;
        if (size > 9 && p[9])
            greet(false);
        if (session.fighting)
            return;
        refuse(why);
        return;
    }
    const Hello h = read_hello(p, size);
    if (!session.match_id)
        session.match_id = h.match_id;
    if (!session.hosting && !session.keyed)
        take_kept_key();
    if (!session.hosting && !session.keyed && h.give) {
        std::memcpy(session.match_key, h.key, KEY);
        session.keyed = true;
    }
    bool fresh = !same(h.nonce, session.their_nonce, KEY);
    std::memcpy(session.their_nonce, h.nonce, KEY);
    bool answers = same(h.heard, session.my_nonce, KEY);
    uint8_t expected[MAC];
    proof(session.match_key, h.seat & 1, session.my_nonce, session.their_nonce, expected);
    if (!session.keyed || !answers || (h.seat & 1) == session.seat || !same(expected, h.proof, MAC)) {
        session.matched = false;
        if (fresh || h.ask)
            greet(false);
        /* They have seen this connection's number, so they are not merely early: they do not hold the key. */
        if (answers && (session.bound || (session.keyed && !session.hosting)) && !session.fighting)
            refuse("the other computer does not have this match");
        return;
    }
    session.matched = true;
    session.refusal.clear();
    session.said.clear();
    session.differs = Difference();
    session.their_seat = { h.faith & 7, (h.cls_level & 15) % 3, (h.lobby & 1) != 0, (h.cls_level >> 4) % 3 };
    if (session.lobby && !session.lobby_hosting) {
        session.resuming = h.lobby & 4;
        /* Said in the greeting itself: a separate message can arrive after this side has already gone into the game. */
        if (h.flags & 16) {
            session.host_had_lost = true;
            drop_ended_match(h.term);
        }
        if (!session.ready && !session.creating) {
            session.seat = 1 - (h.seat & 1);
            session.hosting = false;
            if (h.lobby & 2)
                session.started = true;
        }
    }
    /* A guest the computer covered may have been defeated while away, when nobody was there to hear it. */
    if (!session.hosting && (h.flags & 32) && !session.over) {
        if (session.lobby) {
            session.host_had_lost = session.guest_had_lost = true;
            session.mine_seat.ready = session.ready = false;
            drop_ended_match(h.term);
        } else if (h.term >= session.term) {
            /* Ending pauses the game, which inside a battle would leave it unfinishable. */
            if (session.fighting)
                session.defeated_away = true;
            else
                end_match(false, false);
        }
    }
    uint32_t their_term = h.term, their_epoch = h.epoch;
    bool they_host = h.flags & 1, they_ready = h.flags & 2;
    session.their_fighting = h.flags & 8;
    /* They are here, so a goodbye still waiting out this battle is out of date. */
    session.waiting.erase(std::remove_if(session.waiting.begin(), session.waiting.end(), [](const auto &w) { return w.first == LOM_NET_BYE; }),
                  session.waiting.end());
    if (session.fighting) {
        if (h.ask || fresh)
            greet(false);
        return;
    }
    if (their_term > session.term || (their_term == session.term && they_host && session.hosting && session.seat == 1)) {
        if (session.hosting)
            demote();
        session.term = their_term;
    } else if (session.term > their_term && !session.hosting) {
        session.hosting = true;
    }
    if (h.ask || fresh)
        greet(false);
    if (their_term != session.term)
        return;
    session.greeted = true;
    hold(false);
    /* A guest rejoining after the host was defeated was not connected to hear it. */
    if (session.hosting && session.over && session.lost_match && !they_ready)
        net.send(LOM_NET_DEFEATED, nullptr, 0);
    /* A newer turn, or the computer on this side, means the turn on screen is no longer this player's to play. */
    if (!session.hosting && they_host && (their_epoch > session.epoch || (h.flags & 4)) && session.ready && !session.frozen)
        freeze(true);
    if (session.hosting && !they_host && they_ready) {
        if (session.away)
            session.returning = true;
        else if (session.hand_back_by)
            SAY("the returned player waits until the computer's orders are stopped");
        else if (session.ready && session.epoch_state.empty() && !session.unsent)
            publish();
        else if (their_epoch < session.epoch && session.sent_epoch != session.epoch)
            send_state();
    } else if (!session.hosting && they_host && session.sent_by_me && their_epoch < session.epoch && session.sent_epoch != session.epoch) {
        send_state();
    }
}

void lost_peer()
{
    session.peer = session.greeted = session.returning = session.matched = session.their_fighting = false;
    std::memset(session.my_nonce, 0, KEY);
    std::memset(session.their_nonce, 0, KEY);
    session.sent_epoch = 0;
    if (session.hosting && session.epoch && !session.away && !session.over && !session.fighting)
        hold(true);
}

/** The link can stay up after the other machine has gone, so silence is what counts; the host gives up first. */
void heartbeat()
{
    time_t now = std::time(nullptr);
    bool switched = take_rules(session.setup);
    static bool told;
    if (told != session.fighting) {
        told = session.fighting;
        switched = true;
        SAY("%s", session.fighting ? "in a battle" : "the battle is over");
    }
    if (session.met && (switched || now - session.beat >= BEAT)) {
        session.beat = now;
        greet(switched);
    }
    /* The creator's seat is kept from the start; the guest's once the match is theirs, so a lobby place stays open. */
    if (session.linked && (session.seat == 0 || session.bound) && now - session.seat_kept >= BEAT) {
        session.seat_kept = now;
        net.send(LOM_NET_KEEP_SEAT, session.seat_key, KEY);
    }
    if (!session.sent_by_me || session.confirmed || !session.peer || session.over || session.fighting || session.their_fighting) {
        session.late_since = 0;
    } else if (!session.late_since || session.late_epoch != session.epoch) {
        session.late_epoch = session.epoch;
        session.late_since = now;
    } else if (now - session.late_since > CONFIRM_PATIENCE && session.late_told != session.epoch) {
        session.late_told = session.epoch;
        message_box("Your friend's game has not confirmed your turn. If it stays like this, both of you should leave the game and use Resume.");
    }
    if (session.peer && now - session.heard_at > (session.hosting ? HOST_PATIENCE : GUEST_PATIENCE)) {
        SAY("the other player has gone quiet");
        lost_peer();
    }
}

/** Judged before a byte is read: each type has its own largest size, and a peer only so many messages in ten seconds. */
bool within_limits(int type, size_t size)
{
    static time_t since;
    static unsigned messages, states;
    static size_t bytes;
    time_t now = std::time(nullptr);
    if (now - since >= 10) {
        since = now;
        messages = states = 0;
        bytes = 0;
    }
    size_t most = type == LOM_NET_STATE   ? size_t(LOM_NET_MAX_PAYLOAD)
                  : type == LOM_NET_HELLO ? HELLO_BASE + 255 * MOD_ENTRY + AUTH
                  : type == LOM_NET_ACK   ? 12
                  : type == LOM_NET_RESEND ? 4
                                           : 0;
    bytes += size;
    bool ok = size <= most && ++messages <= 200 && (type != LOM_NET_STATE || ++states <= 8) &&
              bytes <= 4u * LOM_NET_MAX_PAYLOAD;
    static time_t told;
    if (!ok && told != since) {
        told = since;
        SAY("refused message type %d size %zu: over the limit", type, size);
    }
    return ok;
}

void on_message(int type, const uint8_t *p, size_t size)
{
    if (type >= LOM_NET_STATE && type <= LOM_NET_HELLO && !within_limits(type, size))
        return;
    if ((type == LOM_NET_SEAT_TAKEN || type == LOM_NET_SEAT_MOVED) && !size)
        session.seat_event = type;
    if (session.refused || session.seat_event)
        return;
    if (type >= LOM_NET_STATE && type < LOM_NET_HELLO && !session.matched && !session.replaying) {
        SAY("ignored message type %d from a player not yet checked", type);
        return;
    }
    if (type >= LOM_NET_STATE && type <= LOM_NET_HELLO && !session.replaying) {
        session.heard_at = std::time(nullptr);
        if (!session.peer) {
            SAY("peer heard again");
            session.peer = true;
            session.sent_epoch = 0;
            greet(true);
        }
    }
    if (session.fighting && (type == LOM_NET_STATE || type == LOM_NET_RESEND || type == LOM_NET_BYE || type == LOM_NET_DEFEATED)) {
        if (session.waiting.size() >= 4)
            session.waiting.erase(session.waiting.begin());
        session.waiting.emplace_back(type, std::vector<uint8_t>(p, p + size));
        return;
    }
    if (type == LOM_NET_PEER_UP && !size) {
        if (!session.peer)
            session.heard_at = std::time(nullptr);
        session.peer = session.met = true;
        session.sent_epoch = 0;
        session.move_seat = false;
        SAY("peer up");
        greet(true);
    } else if ((type == LOM_NET_PEER_DOWN || type == LOM_NET_SEAT_CHANGED) && !size) {
        SAY("peer down");
        lost_peer();
    } else if (type == LOM_NET_HELLO) {
        heard_hello(p, size);
    } else if (type == LOM_NET_ROUTE && !size) {
        session.tell_address = !session.told_address;
    } else if (type == LOM_NET_BYE && !size) {
        if (!session.over && !session.epoch_state.empty())
            carry_on("The other player has left. The computer plays for them until they return.");
    } else if (type == LOM_NET_DEFEATED && !size) {
        if (session.lobby) {
            session.host_had_lost = true;
            session.mine_seat.ready = session.ready = false;
            drop_ended_match(session.term);
        } else {
            end_match(true, false);
        }
    } else if (type == LOM_NET_STATE) {
        apply_state(p, size);
    } else if (type == LOM_NET_ACK && size == 12 && get64(p + 4) <= TOO_LARGE) {
        if (get64(p + 4) == REFUSED && get32(p) == session.epoch) {
            SAY("the other player could not open epoch %u", session.epoch);
            message_box("Your friend's game could not open your turn, so the match cannot go on. Leave the game; it stays in Resume.");
        } else if (get64(p + 4) == TOO_LARGE && get32(p) == session.epoch + 1) {
            SAY("the other player's turn is too large to send");
            message_box("Your friend's turn is too large to send, so the match cannot go on. The last turn you both had is kept.");
        }
    } else if (type == LOM_NET_ACK && size == 12) {
        if (get32(p) == session.epoch) {
            SAY("peer epoch %u hash %016llx %s", session.epoch, (unsigned long long)get64(p + 4),
            get64(p + 4) == session.epoch_hash ? "equal" : "MISMATCH");
            if (get64(p + 4) == session.epoch_hash && !session.confirmed) {
                session.bound = true;
                session.confirmed = true;
                keep_match();
            }
        }
    } else if (type == LOM_NET_RESEND && size == 4 && session.hosting && get32(p) == session.epoch && !session.epoch_state.empty()) {
        SAY("resending epoch %u", session.epoch);
        send_state();
    } else {
        SAY("refused message type %d size %zu", type, size);
    }
}

void command()
{
    char line[512] = "";
    FILE *f = session.control ? std::fopen(session.control, "r") : nullptr;
    if (!f)
        return;
    if (!std::fgets(line, sizeof line, f))
        line[0] = 0;
    std::fclose(f);
    unlink(session.control);
    if (!std::strncmp(line, "ready", 5)) {
        session.wanted = true;
    } else if (!std::strncmp(line, "poke", 4)) {
        (*reinterpret_cast<int *>(g_5aa12c + 32140))++;
        SAY("poked: day is now %d", day());
    } else if (!std::strncmp(line, "run ", 4)) {
        line[std::strcspn(line, "\n")] = 0;
        session.pending_script = line + 4;
    } else if (!std::strncmp(line, "leave", 5)) {
        net.send(LOM_NET_BYE, nullptr, 0);
        SAY("left the game");
        session.service = nullptr;
    } else if (!std::strncmp(line, "takeover", 8) && session.ready) {
        take_over();
    } else if (!std::strncmp(line, "drop", 4)) {
        net.close();
        session.linked = false;
        session.lost = std::time(nullptr);
        SAY("dropped the connection");
        lost_peer();
#ifdef LOM_RTC
    } else if (!std::strncmp(line, "undirect", 8)) {
        lom_net_rtc_undirect();
        SAY("direct connection dropped for a test");
#endif
    } else if (!std::strncmp(line, "hash", 4)) {
        SAY("hash epoch %u now %016llx day %d player %d", session.epoch, (unsigned long long)hash_game(), day(), cur_player());
    }
}

/** The proof's lobby: the second player of a new game is a person, run from the guest's machine. */
void make_second_seat_human()
{
    *reinterpret_cast<int *>(g_5aa12c + PLAYERS + STRIDE + FLAGS) &= ~FLAG_COMPUTER;
    SAY("player 1 is now a person");
}

/** Loads the kept match over the game on screen. The side comes from the file; who hosts is this run's choice. */
bool take_up_match(bool as_host)
{
    std::vector<uint8_t> m;
    if (session.resume_path.empty() || !read_file(session.resume_path, m))
        return false;
    KeptMatch k;
    if (!parse_kept(m, k)) {
        SAY("the kept match cannot be read");
        return false;
    }
    if (std::memcmp(k.version, session.setup.version, VERSION_FIELD)) {
        SAY("the kept match is from openlom %s", plain(k.version).c_str());
        return false;
    }
    std::vector<uint8_t> state = std::move(k.state);
    session.seat = k.seat;
    session.told_address = true;
    session.hosting = as_host;
    if (vet_state(state) != 1 || !load_bytes(state)) {
        SAY("the kept match would not load");
        return false;
    }
    session.match_id = k.match_id;
    std::memcpy(session.match_key, k.key, KEY);
    session.keyed = true;
    session.bound = k.bound;
    take_seat_key(k);
    session.term = k.term;
    session.epoch = session.good_epoch = k.epoch;
    g_573428 = int(session.kept_seed = k.seed);
    *lom_holdrand_ptr() = session.kept_hold = k.hold;
    session.epoch_hash = k.epoch_hash;
    session.confirmed = k.confirmed;
    std::memcpy(session.saved_faith, k.faith, 2);
    std::memcpy(session.saved_class, k.cls, 2);
    session.sent_by_me = !session.confirmed;
    session.epoch_state = std::move(state);
    session.away = session.hosting && !person(1 - session.seat);
    show_own_view();
    freeze(!mine(cur_player()));
    if (session.hosting && !session.away)
        hold(true);
    SAY("resumed the match as %s, side %d, term %u epoch %u day %d player %d", session.hosting ? "host" : "guest", session.seat, session.term,
        session.epoch, day(), cur_player());
    return true;
}

/** The newest kept match, for a run told to resume without going through the menus. */
std::string newest_match()
{
    std::vector<lom_net_saved> all = lom_netplay_saved();
    return all.empty() ? std::string() : all.front().path;
}

void start_match()
{
    take_setup(session.setup);
    if (session.resume && session.resume_path.empty() && !session.from_menu)
        session.resume_path = newest_match();
    if (session.resume && take_up_match(session.hosting))
        return;
    if (session.resume && session.hosting) {
        const char *why = "This match could not be opened. It is still in Resume and has not been changed.";
        lom_netplay_leave(false);
        session.refusal = why;
        message_box(why);
        return;
    }
    if (session.hosting) {
        std::random_device r;
        if (!session.match_id)
            session.match_id = uint64_t(r()) << 32 | r() | 1;
        make_second_seat_human();
    } else {
        local_player() = session.seat;
        freeze(true);
    }
}

void trace()
{
    static int last_player = -1, last_day = -1, n;
    if (day() <= 0 || (cur_player() == last_player && day() == last_day))
        return;
    last_player = cur_player();
    last_day = day();
    char path[512];
    std::snprintf(path, sizeof path, "%s/t%d.sav", session.trace_dir, n);
    uint32_t seed = g_573428, hold = *lom_holdrand_ptr();
    double start = now_ms();
    int ok = lom_e_save(g_5aa12c, path);
    SAY("save took %.1f ms", now_ms() - start);
    SAY("turn %d day %d player %d tick %d gamerand %u holdrand %u saved %d", n++, last_day, last_player, net_tick, seed,
        hold, ok);
    if (session.reload_test && last_player == 0 && n > 1) {
        std::vector<uint8_t> s;
        bool loaded = read_file(path, s) && load_bytes(s);
        g_573428 = int(seed);
        *lom_holdrand_ptr() = hold;
        SAY("reloaded %d", loaded);
    }
}

const char *const FAITHS[] = { "LIFE", "DEATH", "ORDER", "CHAOS", "FIRE", "WATER", "EARTH", "AIR" };
const char *const CLASSES[] = { "WARRIOR", "WIZARD", "THIEF" };

/**
 * Both machines build the same world from the two choices, so the game's screens are set up as in any new game;
 * the guest then replaces its own world with the host's.
 */
void create_game()
{
    lom_net_seat first = session.lobby_hosting ? session.mine_seat : session.their_seat, second = session.lobby_hosting ? session.their_seat : session.mine_seat;
    int host_side = session.lobby_hosting ? session.seat : 1 - session.seat;
    if (session.resuming && session.lobby_hosting) {
        first = { session.saved_faith[0], session.saved_class[0], true };
        second = { session.saved_faith[1], session.saved_class[1], true };
    } else {
        if (host_side == 1)
            std::swap(first, second);
        session.saved_faith[0] = uint8_t(first.faith);
        session.saved_faith[1] = uint8_t(second.faith);
        session.saved_class[0] = uint8_t(first.cls);
        session.saved_class[1] = uint8_t(second.cls);
    }
    std::string own = std::string("/user_champion_type ") + CLASSES[session.saved_class[session.seat]] + " def /user_faith_type " +
                      FAITHS[session.saved_faith[session.seat]] + " def";
    auto leader = [&](int player) {
        return std::to_string(player) + " pikfaithdict begin leader_unit_type_dict " + CLASSES[session.saved_class[player]] +
               " get " + FAITHS[session.saved_faith[player]] + " get end setleaderunittype\n";
    };
    SAY("making the world");
    session.creating = true;
    session.people = 2;
    run_script("userdict begin /custom_game 0 def /scenario_game 0 def /easter 0 def " + own +
               " end\nnewdlg closeifopen\n" + std::to_string(first.level) +
               " setdifficultylevel\nresetnetworking 8 newgame\n" + leader(0) + leader(1) +
               "1 selectscenario startgame\n");
    session.creating = false;
    session.wanted = true;
    SAY("world made");
}

void step()
{
    if (session.trace_dir)
        trace();
    if (!session.service)
        return;
    if (lom_files_confine_match(session.work.c_str(), 1) != LOM_OK) {
        SAY("cannot confine file access; leaving");
        lom_netplay_leave(false);
        return;
    }
    session.fighting = session.ready && battle_on();
    command();
    if (!session.service)
        return;
    if (session.lobby && session.started && !session.creating && !session.ready && !session.wanted && !session.host_had_lost)
        create_game();
    if (!session.ready && !session.creating && session.wanted && day() > 0 && on_adventure_map()) {
        session.ready = true;
        SAY("in a game, seat %d", session.seat);
        start_match();
        if (!session.service)
            return;
        session.lobby = false;
        if (session.hosting && session.from_menu && !session.epoch && session.epoch_state.empty())
            freeze(true);
        if (session.peer)
            greet(true);
    }
    if (!session.ready && !session.lobby)
        return;
    if (!session.linked && std::time(nullptr) - session.lost >= 3) {
        if (!session.seat_keyed) {
            random_bytes(session.seat_key);
            session.seat_keyed = true;
        }
        std::string who = std::string(seat_token()) + "&k=";
        for (uint8_t b : session.seat_key) {
            char hex[3];
            std::snprintf(hex, sizeof hex, "%02x", b);
            who += hex;
        }
        session.linked = net.open(session.service, session.room, session.seat, who.c_str(), session.move_seat);
        SAY("link %s", session.linked ? "opening" : "failed");
        if (!session.linked)
            session.lost = std::time(nullptr);
    }
    bool alive = !session.linked || net.poll(on_message);
    if (session.seat_event && !session.fighting) {
        int why = session.seat_event;
        session.seat_event = 0;
        seat_lost(why);
        return;
    }
    if (session.linked && !alive) {
        SAY("link lost");
        net.close();
        session.linked = false;
        session.lost = std::time(nullptr);
        lost_peer();
    }
    if (session.refused || (!session.linked && !session.away))
        return;
    heartbeat();
    if (!session.ready || session.fighting)
        return;
    while (!session.waiting.empty() && !session.fighting) {
        auto next = std::move(session.waiting.front());
        session.waiting.erase(session.waiting.begin());
        /* It passed the player check when it arrived; that player may have gone since. */
        session.replaying = true;
        on_message(next.first, next.second.data(), next.second.size());
        session.replaying = false;
        session.fighting = battle_on();
    }
    if (session.defeated_away) {
        session.defeated_away = false;
        end_match(false, false);
    }
    if (session.take_wanted) {
        session.take_wanted = false;
        take_over();
    }
    if (session.hosting && session.epoch && session.greeted == false && !session.peer && !session.away && !session.over)
        hold(true);
    /* The game turns the screen to whoever is due, as for people at one machine; this machine only ever shows its own side. */
    if (session.hosting && session.ready && !session.frozen && current_user() != session.seat)
        show_own_view();
    if (cur_player() != session.was) {
        bool arrived = session.was >= 0 && !session.frozen && session.epoch && mine(cur_player()) && person(cur_player());
        session.was = cur_player();
        SAY("turn: day %d player %d", day(), session.was);
        if (arrived && session.away && session.was == session.seat) {
            publish();
            return;
        }
        if (arrived) {
            show_own_view();
            call_the_player();
        }
    }
    if (session.over || session.held)
        return;
    if (session.tell_address && !session.away && !session.frozen && mine(cur_player()) && person(cur_player())) {
        session.tell_address = false;
        session.told_address = true;
        message_box("You are connected directly, so the other player can see your internet address.");
    }
    if (session.returning && cur_player() == session.seat) {
        session.returning = session.away = false;
        set_computer(1 - session.seat, false);
        session.hand_back_by = now_ms() + HAND_BACK_LIMIT_MS;
        session.hand_back_told = false;
        return;
    }
    if (session.epoch && defeated(session.seat)) {
        end_match(false, true);
        return;
    }
    if (session.hand_back_by) {
        hand_back();
        return;
    }
    if (session.unsent || !session.untaken.empty()) {
        if (std::time(nullptr) < session.retry_at || session.leaving)
            return;
        if (session.unsent) {
            publish();
        } else {
            std::vector<uint8_t> m = std::move(session.untaken);
            session.untaken.clear();
            apply_state(m.data(), m.size());
        }
        return;
    }
    bool other_died = session.hosting && session.epoch && !session.frozen && defeated(1 - session.seat);
    bool due = !session.frozen && session.epoch && !mine(cur_player()) && (!session.hosting || person(cur_player()));
    if (session.leaving) {
        if (++session.leaving > 3) {
            session.leaving = 0;
            publish();
        }
        return;
    }
    if (due || other_died) {
        session.leaving = 1;
        if (!session.hosting)
            freeze(true);
        return;
    }
    time_t now = std::time(nullptr);
    if (session.frozen && session.epoch && now - session.checked >= 3) {
        session.checked = now;
        uint64_t h = hash_game();
        if (h && h != session.held_hash && session.resends++ < MAX_RESEND) {
            SAY("drift: epoch %u is %016llx, should be %016llx; reloading the held state", session.epoch,
                (unsigned long long)h, (unsigned long long)session.held_hash);
            bool ok = load_bytes(session.epoch_state);
            uint64_t want = session.held_hash;
            show_own_view();
            freeze(true);
            h = session.held_hash;
            session.held_hash = want;
            SAY("repair %s hash %016llx %s", ok ? "loaded" : "failed", (unsigned long long)h,
                h == want ? "equal" : "MISMATCH");
        }
    }
}

int hook(unsigned type)
{
    static bool inside;
    if (type) {
        if (type >= 0x300 && type < 0x400)
            return lom_netmenu_typing() || ((session.frozen || session.held) && !session.fighting);
        if (type >= 0x400 && type < 0x500)
            return (session.frozen || session.held) && !session.fighting && !lom_netmenu_panel();
        return 0;
    }
    if (!inside) {
        inside = true;
        step();
        show_notices();
        lom_netmenu_step();
        inside = false;
        if (!session.pending_script.empty()) {
            std::string path;
            path.swap(session.pending_script);
            SAY("run %s", path.c_str());
            lom_e_run(game_script_vm, path.c_str());
        }
    }
    return 0;
}

/** Two for as long as a match made in the menus lasts, so that its scripts treat both seats as people. */
void net_numcomputers(GameScript *vm)
{
    if (session.people == 1) {
        op_numcomputers(vm);
        return;
    }
    /* The operator reads one count from the network object; an object full of that count answers it. */
    static int two[1024];
    std::fill(two, two + 1024, session.people);
    void *kept = network_session;
    network_session = two;
    op_numcomputers(vm);
    network_session = kept;
}

void take_numcomputers()
{
    uintptr_t from = reinterpret_cast<uintptr_t>(&op_numcomputers), to = reinterpret_cast<uintptr_t>(&net_numcomputers);
    /* The table sits below the operator names and is only 4-byte aligned. */
    for (char *at = lom_data0; at + sizeof from <= g_56ab14; at += 4)
        if (!std::memcmp(at, &from, sizeof from)) {
            std::memcpy(at, &to, sizeof to);
            return;
        }
    SAY("the numcomputers operator was not found; a new match would have one person");
}


void begin(const std::string &code, bool hide)
{
    session.reached_at = now_ms();
    lom_netplay_leave(false);
    lom_netplay_dir();
    session.code_text = code;
    const char *url = std::getenv("LOM_NET_SERVICE");
    session.service = url && *url ? url : LOM_NET_DEFAULT_SERVICE;
    session.room = session.code_text.c_str();
#ifdef LOM_RTC
    lom_net_rtc_hide = hide;
#endif
    session.from_menu = session.lobby = true;
    session.lost = 0;
}

}

const std::string &lom_netplay_dir()
{
    if (session.work.empty()) {
        const char *dir = SDL_getenv("LOM_USER_DIR");
        if (dir && *dir) {
            session.work = dir;
        } else if (char *pref = SDL_GetPrefPath("lom-native", "Lords of Magic")) {
            session.work = pref;
            SDL_free(pref);
            session.work.pop_back();
        } else {
            session.work = ".";
        }
        session.work += "/netplay";
        SDL_CreateDirectory(session.work.c_str());
    }
    return session.work;
}

lom_net_view lom_netplay_view()
{
    lom_net_view v = {};
    v.from_menu = session.from_menu;
    v.online = session.service != nullptr;
    v.lobby = session.lobby;
    v.creating = session.creating || (session.lobby && session.started);
    v.peer = session.peer;
    v.matched = session.peer && session.matched;
#ifdef LOM_RTC
    v.direct = lom_net_rtc_direct();
#endif
    v.hosting = session.lobby ? session.lobby_hosting : session.hosting;
    v.held = session.held;
    v.away = session.away;
    v.fighting = session.fighting;
    v.their_battle = session.peer && session.their_fighting;
    v.resuming = session.resuming;
#ifdef LOM_RTC
    if (!session.service || lom_net_rtc_up() || v.direct)
        session.reached_at = now_ms();
    v.cut = now_ms() - session.reached_at > 8000;
#endif
    v.in_game = session.ready;
    v.awaiting = session.from_menu && session.ready && !session.hosting && !session.epoch;
    v.my_turn = session.over || (session.ready && !session.frozen && !session.held && (!session.hosting || mine(cur_player())));
    // The guest's last state predates the computer turns, so the host's next turn is a day later.
    v.day = session.lobby ? int(session.saved_day) : day() + (session.seat == 1 && cur_player() > 1 ? 1 : 0);
    v.mine = session.mine_seat;
    v.theirs = session.their_seat;
    v.code = session.code_text;
    v.host_lost = session.host_had_lost;
    v.differs = session.differs.lines;
    v.can_follow = session.differs.can_follow;
    v.can_restart = session.differs.can_restart;
    v.can_update = session.differs.can_update;
    v.summary = session.differs.summary;
    v.can_look = session.differs.can_look;
    v.can_get = session.differs.can_get;
    v.updates = session.differs.updates;
    v.originals = session.differs.originals;
    v.get = session.differs.get;
    v.get_name = session.differs.get_name;
    v.refusal = session.guest_had_lost ? "You were defeated while you were away."
                : session.host_had_lost ? "The host was defeated while you were away. You have won."
                                        : session.refusal;
    return v;
}

void lom_netplay_follow()
{
    if (session.hosting || !session.differs.can_follow)
        return;
    follow_host(session.differs.mode, session.differs.fixes);
    take_rules(session.setup);
    session.refused = false;
    session.said.clear();
    session.refusal.clear();
    session.differs = Difference();
    greet(true);
}

bool lom_netplay_match_and_restart()
{
    if (session.hosting || !session.differs.can_restart)
        return false;
    uint8_t mode = session.differs.mode;
    uint32_t fixes = session.differs.fixes;
    const bool set_mods = session.differs.set_mods;
    std::string mods;
    for (const auto &id : session.differs.load)
        mods += (mods.empty() ? "" : ",") + id;
    lom_netplay_leave(false);
    follow_into_restart(mode, fixes);
    if (set_mods)
        SDL_setenv_unsafe("LOM_NET_MODS", mods.empty() ? "-" : mods.c_str(), 1);
    return true;
}

void lom_netplay_recheck()
{
    if (session.their_hello.empty() || !session.peer)
        return;
    Difference differs = difference(session.setup, session.match_id, session.their_hello.data(), session.their_hello.size(), session.hosting);
    if (!differs.lines.empty()) {
        session.differs = differs;
        return;
    }
    session.differs = Difference();
    session.refused = false;
    session.said.clear();
    session.refusal.clear();
    greet(true);
}

bool lom_netplay_host(const std::string &code, const std::string &saved, lom_net_seat mine, bool hide)
{
    KeptMatch k;
    if (!saved.empty() && !read_kept(saved, k))
        return false;
    begin(code, hide);
    session.lobby_hosting = session.hosting = true;
    session.seat = 0;
    session.mine_seat = mine;
    if (!saved.empty()) {
        session.resume = session.resuming = true;
        session.resume_path = saved;
        session.seat = k.seat;
        session.match_id = k.match_id;
        session.saved_day = k.day;
        std::memcpy(session.saved_faith, k.faith, 2);
        std::memcpy(session.saved_class, k.cls, 2);
        std::memcpy(session.match_key, k.key, KEY);
        session.keyed = true;
        session.bound = k.bound;
        take_seat_key(k);
        session.mine_seat = { session.saved_faith[session.seat], session.saved_class[session.seat], true };
    }
    take_setup(session.setup);
    return true;
}

bool lom_netplay_join(const std::string &code, lom_net_seat mine, bool hide)
{
    begin(code, hide);
    /* begin() leaves the earlier session, which drops whatever rules were being followed. */
    resume_following();
    session.lobby_hosting = session.hosting = false;
    session.seat = 1;
    session.mine_seat = mine;
    /* A copy of the match brought from another computer carries the secret that moves the seat here. */
    for (const auto &kept : lom_netplay_saved()) {
        KeptMatch k;
        if (read_kept(kept.path, k) && code == std::string(reinterpret_cast<const char *>(k.code), strnlen(reinterpret_cast<const char *>(k.code), CODE_SIZE))) {
            take_seat_key(k);
            break;
        }
    }
    take_setup(session.setup);
    return true;
}

void lom_netplay_choose(lom_net_seat mine)
{
    session.mine_seat = mine;
    if (session.peer)
        greet(false);
}

bool lom_netplay_start()
{
    if (!session.lobby || !session.lobby_hosting || !session.peer || !session.matched || !session.their_seat.ready)
        return false;
    if (!session.resuming && session.their_seat.faith == session.mine_seat.faith)
        return false;
    session.started = true;
    greet(false);
    return true;
}

/** Ends the session; the kept match stays, so it can be resumed. */
void lom_netplay_leave(bool tell)
{
    if (!session.work.empty())
        lom_files_confine_match(session.work.c_str(), 0);
    if (tell && session.service && session.ready)
        net.send(LOM_NET_BYE, nullptr, 0);
    if (session.linked)
        net.close();
    if (session.ready) {
        run_script("userdict /lombarterproc known{userdict /lombarterproc get setbarterproc}if\n");
        paused() = 0;
    }
    session.service = session.room = nullptr;
    session.linked = session.peer = session.ready = session.frozen = session.wanted = session.sent_by_me = session.over = session.held = session.greeted = session.away = session.returning = false;
    session.tell_address = session.told_address = session.matched = session.refused = session.resume = session.confirmed = session.move_seat = session.met = session.keyed = session.bound = false;
    std::memset(session.match_key, 0, KEY);
    std::memset(session.seat_key, 0, KEY);
    session.seat_keyed = false;
    session.seat_kept = 0;
    session.lost_match = session.host_had_lost = session.guest_had_lost = session.defeated_away = false;
    session.noticed.clear();
    session.lasting.clear();
    session.differs = Difference();
    session.their_hello.clear();
    if (stop_following())
        show_own_rules();
    std::memset(session.my_nonce, 0, KEY);
    std::memset(session.their_nonce, 0, KEY);
    session.lobby = session.lobby_hosting = session.started = session.creating = session.resuming = session.from_menu = false;
    session.people = 1;
    session.match_id = 0;
    session.seat_event = 0;
    session.offered = session.term = session.sent_epoch = session.epoch = session.good_epoch = session.kept_seed = session.kept_hold = session.saved_day = 0;
    session.epoch_hash = session.held_hash = 0;
    session.epoch_state.clear();
    session.resends = session.leaving = 0;
    session.unsent = session.disk_warned = false;
    session.untaken.clear();
    session.retry_at = 0;
    session.was = -1;
    session.before = { -1, -1, -1 };
    session.lost = session.beat = session.heard_at = session.checked = 0;
    session.said.clear();
    session.refusal.clear();
    session.code_text.clear();
    session.resume_path.clear();
    session.notices.clear();
    session.notice_checked = 0;
    session.notice_up = false;
    session.hand_back_by = 0;
    session.mine_seat = session.their_seat = {};
    /* What a battle was holding back belongs to the match being left. */
    session.waiting.clear();
    session.take_wanted = session.fighting = session.their_fighting = false;
    session.pending_script.clear();
    session.too_large_told = session.late_epoch = session.late_told = 0;
    session.late_since = 0;
}

void lom_netplay_take_over() { take_over(); }

bool lom_netplay_available()
{
#ifdef LOM_RTC
    return true;
#else
    const char *url = std::getenv("LOM_NET_SERVICE");
    return url && !std::strncmp(url, "ws://", 5);
#endif
}

std::string lom_netplay_cannot_resume(const std::string &path)
{
    KeptMatch k;
    if (!read_kept(path, k))
        return "This match cannot be read by this openlom. It has been kept.";
    char mine[VERSION_FIELD] = {};
    std::snprintf(mine, sizeof mine, "%s", LOM_VERSION_STRING);
    if (std::memcmp(k.version, mine, VERSION_FIELD))
        return "This match needs openlom " + plain(k.version) + ". It has been kept.";
    if (vet_state(k.state) != 1)
        return "This saved match is damaged or cannot be checked. It has been kept.";
    return std::string();
}

std::vector<lom_net_saved> lom_netplay_saved()
{
    std::vector<std::pair<long long, lom_net_saved>> found;
    std::string dir = lom_netplay_dir();
    int count = 0;
    char **names = SDL_GlobDirectory(dir.c_str(), "match-*.dat", 0, &count);
    for (int i = 0; names && i < count; i++) {
        std::string path = dir + "/" + names[i];
        KeptMatch k;
        if (!read_kept(path, k))
            continue;
        int side = k.seat;
        long long when = (long long)k.when;
        found.push_back({ when, { path, k.faith[side], k.faith[1 - side], int(k.day), when } });
    }
    SDL_free(names);
    std::sort(found.begin(), found.end(), [](const auto &a, const auto &b) { return a.first > b.first; });
    std::vector<lom_net_saved> out;
    for (auto &f : found)
        out.push_back(f.second);
    return out;
}

void lom_netplay_delete(const std::string &path)
{
    std::remove(path.c_str());
    size_t at = path.rfind("match-");
    if (at != std::string::npos)
        for (const char *kind : { "own-", "brains-" })
            std::remove((path.substr(0, at) + kind + path.substr(at + 6)).c_str());
}

void lom_netplay_run(const std::string &script)
{
    lom_netplay_dir();
    run_script(script);
}

namespace {

struct Install {
    Install()
    {
        take_inherited();
        take_numcomputers();
        session.trace_dir = std::getenv("LOM_NET_TRACE");
        session.reload_test = std::getenv("LOM_NET_RELOAD") != nullptr;
        session.control = std::getenv("LOM_NET_CONTROL");
        session.room = std::getenv("LOM_NET_ROOM");
        const char *dir = std::getenv("LOM_USER_DIR");
        /* A room in the environment is a match set up without the menus, as the test runs do. */
        if (session.room && dir) {
            session.work = std::string(dir) + "/netplay";
            SDL_CreateDirectory(session.work.c_str());
            session.service = std::getenv("LOM_NET_SERVICE");
            if (!session.service)
                session.service = LOM_NET_DEFAULT_SERVICE;
            const char *s = std::getenv("LOM_NET_SEAT");
            session.seat = s && !std::strcmp(s, "1");
            session.hosting = session.seat == 0;
            const char *again = std::getenv("LOM_NET_RESUME");
            if (again) {
                session.resume = true;
                session.hosting = !std::strcmp(again, "host");
            }
        }
        lom_netplay_install_menu();
        lom_net_hook_ref = hook;
    }
} install;
}
