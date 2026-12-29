#include "lom_net_auth.h"
#include "lom_net_transport.h"
#include "lom_netplay.h"
#include "lom_state_check.h"
extern "C" {
#include "lom_mods.h"
}
#include "lom_platform.h"
#include "lom_version.h"
#if __has_include("lom_enhanced.h")
#include "lom_enhanced.h"
#include "lom_net_rules.h"
#endif

#include <SDL3/SDL_filesystem.h>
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
extern "C" int g_573428, g_583560;
extern "C" int g_5a8078[], g_5a7d8c;
extern "C" unsigned *lom_holdrand_ptr(void);

int lom_e_save(void *self, const char *path) __asm__("__ZN4E2Sv9save_gameEPKc");
int lom_e_load(void *self, const char *path) __asm__("__ZN10J1Ld48312016load_game_483120El");
int lom_e_sel_player(void *self, int player, int force) __asm__("__ZN4D2Gn10sel_playerEii");
extern "C" char g_584ae8x[];
void lom_e_leader(void *player, int *army, int *unit) __asm__("__ZN10E2Tn4bbb7019tn_find_slot_4bbb70EPiS0_");
extern "C" void *g_5a7b78;
struct ScriptSlot { unsigned tag; union { int i; float f; void *p; }; };
extern ScriptSlot lom_autocalc_should_proc;
void lom_e_run(void *vm, const char *path) __asm__("__ZN4G9Lx7f4d48a0EPKc");
void lom_e_restart_brain(void *brain) __asm__("__ZN4G11M14clear6c_51bc00Ev");
struct GameScript;
void op_numcomputers(GameScript *vm);
/* The engine's table of script operators: pairs of name and function pointers. */
extern "C" char lom_data0[], g_56ab14[];
extern "C" void *g_5d1e84;

namespace {
enum { PLAYERS = 32256, STRIDE = 8384, FLAGS = 5920, BRAIN = 8008, FLAG_ACTIVE = 1, FLAG_COMPUTER = 2 };
enum { STATE_HEAD = 40, HELLO_BASE = 126, MAX_RESEND = 2 };
enum { PROTOCOL = 6, VERSION_FIELD = 24, MATCH_HEAD = 132 };
/* In place of a hash in an acknowledgement, for a turn that will never be taken. */
enum : uint64_t { REFUSED = 0, TOO_LARGE = 1 };
enum { KEY = 16, MAC = 32, AUTH = 2 * KEY + MAC + 1 + KEY };
/* Where the kept match holds this side's seat secret and its room code. */
enum { SEAT_KEY_AT = 59 + VERSION_FIELD + KEY + 1, CODE_AT = SEAT_KEY_AT + KEY, CODE_SIZE = 8 };
enum { MOD_HEX = 64, MOD_NAME = 32, MOD_VERSION = 16, MOD_ENTRY = MOD_NAME + MOD_VERSION, MODS_SENT = 24 };
const uint32_t MATCH_MAGIC = 0x4d4d4f4cu;
enum { BEAT = 3, HOST_PATIENCE = 15, GUEST_PATIENCE = 25, CONFIRM_PATIENCE = 120 };
const uint32_t MAGIC = 0x324d4f4cu;

#ifdef LOM_RTC
const lom_net_transport &net = lom_net_rtc;
#else
const lom_net_transport &net = lom_net_ws;
#endif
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
struct Setup {
    char version[VERSION_FIELD];
    uint64_t data;
    uint8_t mode;
    uint32_t fixes;
    char mods[MOD_HEX];
    std::vector<std::string> listed;
} setup;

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
enum { RETRY_SAVE = 5 };

/* The match being arranged in the menus, before there is a game on screen. */
bool lobby, lobby_hosting, started, creating, resuming, from_menu;
lom_net_seat mine_seat, their_seat;
std::string code_text, refusal, resume_path;
uint32_t saved_day;
uint8_t saved_faith[2], saved_class[2];

int cur_player() { return *reinterpret_cast<const int *>(g_5aa12c + 166400); }
int day() { return *reinterpret_cast<const int *>(g_5aa12c + 32140); }
/** A save taken in from any other screen keeps that screen's state, so the two games would differ. */
bool on_adventure_map() { return g_5a8078[g_5a7d8c << 8] == 2; }
/* The field the script operator incombat reads, without running a script inside a battle. */
bool battle_on() { return reinterpret_cast<const int *>(g_5a7d90)[(g_5a7d8c << 8) + 0x2e8 / 4] == 3; }
int &paused() { return *reinterpret_cast<int *>(g_5aa12c + 32248); }
int &local_player() { return *reinterpret_cast<int *>(g_5a7d90); }
/** The player the screen and input belong to, which a two-people-at-one-machine hand-over changes. */
int current_user() { return reinterpret_cast<const int *>(g_5a7d90)[g_5a7d8c << 8]; }
bool mine(int player) { return hosting ? player != 1 - seat : player == seat; }

int &flags(int player) { return *reinterpret_cast<int *>(g_5aa12c + PLAYERS + (player & 15) * STRIDE + FLAGS); }
bool person(int player) { return !(flags(player) & FLAG_COMPUTER); }
bool active(int player) { return flags(player) & FLAG_ACTIVE; }

#define SAY(...) (std::fprintf(stderr, "netplay: " __VA_ARGS__), std::fputc('\n', stderr))

void create_game();

void random_bytes(uint8_t *to)
{
    std::random_device r;
    for (int i = 0; i < KEY; i += 4) {
        unsigned v = r();
        std::memcpy(to + i, &v, 4);
    }
}

/** Proof that the sender holds the match's secret and has heard the receiver's own number for this connection. */
void proof(int sender, const uint8_t *receiver_nonce, const uint8_t *sender_nonce, uint8_t out[MAC])
{
    uint8_t m[64 + 1 + 2 * KEY];
    m[64] = uint8_t(sender);
    std::memcpy(m + 65, receiver_nonce, KEY);
    std::memcpy(m + 65 + KEY, sender_nonce, KEY);
    lom_hmac(match_key, m + 64, 1 + 2 * KEY, out);
}

void state_mac(const uint8_t *p, size_t size, uint8_t out[MAC])
{
    std::vector<uint8_t> m(64 + size);
    std::memcpy(m.data() + 64, p, size);
    lom_hmac(match_key, m.data() + 64, size, out);
}

bool same(const uint8_t *a, const uint8_t *b, size_t n)
{
    uint8_t d = 0;
    for (size_t i = 0; i < n; i++)
        d |= a[i] ^ b[i];
    return !d;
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

bool write_file(const std::string &path, const uint8_t *data, size_t size)
{
    FILE *f = std::fopen(path.c_str(), "wb");
    if (!f)
        return false;
    bool ok = std::fwrite(data, 1, size, f) == size;
    return std::fclose(f) == 0 && ok;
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

double now_ms()
{
    return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

bool in_battle();
void set_battle_rule();

/** A player is out when switched off, or when their leader is gone and no heir took over (the engine leaves them on). */
bool defeated(int player)
{
    int army = -1, unit = -1;
    if (active(player))
        lom_e_leader(g_5aa12c + PLAYERS + player * STRIDE, &army, &unit);
    return army == -1 && !in_battle();
}

/**
 * Runs script text built only from constants and local numbers; nothing received is ever passed here.
 */
void run_script(const std::string &text)
{
    lom_files_confine_match(work.c_str(), service != nullptr);
    std::string path = work + "/netplay.gs";
    if (write_file(path, reinterpret_cast<const uint8_t *>(text.data()), text.size()))
        lom_e_run(g_5a7b78, path.c_str());
}

void message_box(const std::string &text)
{
    SAY("notice: %s", text.c_str());
    run_script("storydict begin \"" + text + "\" open_messagebox_dialog end\n");
}

/** Reads a number the script leaves behind through the one global it can be popped into; the rule is set again after. */
int script_count(const std::string &text)
{
    run_script(text + " setautocalcshouldbeusedproc\n");
    const ScriptSlot &v = lom_autocalc_should_proc;
    switch (v.tag & 0xff) {
    case 1:
        return v.i;
    case 2:
        return v.i >> 8;
    case 4:
        return int(v.f);
    }
    return -1;
}

/** The leader cannot be looked up while a battle holds the parties. */
bool in_battle()
{
    bool fighting = script_count("incombat{1}{0}ifelse") != 0;
    set_battle_rule();
    return fighting;
}

struct Forces {
    int parties, units, cities;
} before = { -1, -1, -1 };

void set_battle_rule();
void set_barter_rule();

Forces count_forces(int player)
{
    std::string p = std::to_string(player);
    Forces f = { script_count("0 " + p + " {pop 1 add} enumplayerarmies"),
             script_count("0 " + p + " {{pop 1 add} enumunits} enumplayerarmies"),
             script_count("0 " + p + " {pop 1 add} enumplayercities") };
    set_battle_rule();
    set_barter_rule();
    return f;
}

/** Fights between people, and computer attacks on a guest, are always calculated; the rest stay as they were. */
void set_battle_rule()
{
    run_script("{2 copy anythingowner getplayeraistatus 0 eq exch anythingowner getplayeraistatus 0 eq eq "
                   "3 1 roll anythingowner dup getplayeraistatus 0 eq exch " +
                   std::to_string(hosting ? seat : 1 - seat) + " ne and exch pop or}setautocalcshouldbeusedproc\n");
}

/** No screen exists for two people at two machines, and the game would let one of them answer for the other. */
/** Nobody may answer for a remote person: a trade with them is called off, and a computer's approach is noted to tell them. */
void set_barter_rule()
{
    std::string me = std::to_string(seat);
    std::string away = "dup getplayeraistatus 0 eq exch " + me + " ne and";
    run_script("userdict /lombarterproc known not{userdict /lombarterproc getbarterproc put}if "
               "{getbarterplayers " + away + " exch " + away + " or"
               "{getbarterstate 0 eq{getbarterplayers " + me + " eq exch " + me + " eq or"
               "{storydict begin \"Trading between two people is not available online yet.\" open_messagebox_dialog end}"
               "{userdict /lomoffers 1 put}ifelse getbarterplayers pop playercancelbartersession}"
               "{getbarterstate 1 eq{userdict /lomoffers 1 put " + std::to_string(1 - seat) + " playerbarternotinterested}if}ifelse}"
               "{userdict /lombarterproc get exec}ifelse}setbarterproc\n");
}

/** Whether a computer's approach to the other person was called off since this was last asked. */
uint32_t take_offers()
{
    bool any = script_count("userdict /lomoffers known{userdict /lomoffers get}{0}ifelse") == 1;
    run_script("userdict /lomoffers 0 put\n");
    set_battle_rule();
    return any;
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

void put32(std::vector<uint8_t> &to, uint32_t v)
{
    for (int i = 0; i < 4; i++)
        to.push_back(uint8_t(v >> (8 * i)));
}

void put64(std::vector<uint8_t> &to, uint64_t v)
{
    for (int i = 0; i < 8; i++)
        to.push_back(uint8_t(v >> (8 * i)));
}

uint32_t get32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | uint32_t(p[3]) << 24; }
uint64_t get64(const uint8_t *p) { return get32(p) | uint64_t(get32(p + 4)) << 32; }

void mix(uint64_t &h, const void *data, size_t n)
{
    const uint8_t *p = static_cast<const uint8_t *>(data);
    for (size_t i = 0; i < n; i++)
        h = (h ^ p[i]) * 1099511628211ull;
}

void mix_file(uint64_t &h, const std::string &path, const std::string &name)
{
    mix(h, name.c_str(), name.size() + 1);
    lom_file *f = lom_file_open(path.c_str(), "rb");
    if (!f)
        return;
    std::vector<uint8_t> buf(1 << 16);
    for (int64_t n; (n = lom_file_read(f, buf.data(), buf.size())) > 0;)
        mix(h, buf.data(), size_t(n));
    lom_file_close(f);
}

/** Folds every file under a folder into the sum, in an order that does not depend on the platform. */
void mix_folder(uint64_t &h, const std::string &dir, int depth)
{
    std::vector<std::pair<std::string, std::pair<std::string, bool>>> found;
    lom_dirent e;
    int err = 0;
    lom_find *find = lom_find_open((dir + "/*").c_str(), &e, &err);
    for (bool more = find != nullptr; more; more = lom_find_next(find, &e) != 0) {
        std::string key = e.name;
        for (char &c : key)
            if (c >= 'A' && c <= 'Z')
                c += 32;
        if (key == "." || key == "..")
            continue;
        found.push_back({ key, { e.name, e.info.is_dir } });
        for (size_t at = found.size() - 1; at && found[at] < found[at - 1]; at--)
            std::swap(found[at], found[at - 1]);
    }
    if (find)
        lom_find_close(find);
    for (const auto &f : found)
        if (!f.second.second)
            mix_file(h, dir + "/" + f.second.first, f.first);
        else if (depth < 4)
            mix_folder(h, dir + "/" + f.second.first, depth + 1);
}

/** Printable, and nothing that could end the script string a name is put in. */
std::string clean(const char *p, size_t max)
{
    std::string out;
    for (size_t i = 0; i < max && p[i]; i++)
        out += p[i] >= ' ' && p[i] < 127 && !std::strchr("\"\\()", p[i]) ? p[i] : '?';
    return out;
}

/** True when the rules this machine plays by have changed. */
bool take_rules()
{
    uint8_t mode = 0;
    uint32_t fixes = 0;
#if __has_include("lom_enhanced.h")
    mode = lom_mode_get() == LOM_MODE_ENHANCED;
    for (lom_fix_id id : LOM_NET_MATCHED)
        fixes |= uint32_t(lom_fix(id) && !lom_fix_waits(id)) << id;
#endif
    bool changed = mode != setup.mode || fixes != setup.fixes;
    setup.mode = mode;
    setup.fixes = fixes;
    return changed;
}

void take_setup()
{
    std::snprintf(setup.version, sizeof setup.version, "%s", LOM_VERSION_STRING);
    double start = now_ms();
    setup.data = 1469598103934665603ull;
    mix_file(setup.data, "gs.mpq", "gs.mpq");
    mix_file(setup.data, "imp.mpq", "imp.mpq");
    mix_folder(setup.data, "gs", 0);
    take_rules();
    const lom_mods_print *mods = lom_mods_fingerprint();
    std::memcpy(setup.mods, mods->hex, MOD_HEX);
    setup.listed.clear();
    for (int i = 0; i < mods->count && i < MODS_SENT; i++) {
        std::string entry = clean(mods->mods[i].name, MOD_NAME - 1);
        entry.resize(MOD_NAME, '\0');
        entry += clean(mods->mods[i].version, MOD_VERSION - 1);
        entry.resize(MOD_ENTRY, '\0');
        setup.listed.push_back(entry);
    }
    SAY("setup: version %s data %016llx mode %u fixes %08x mods %d %.16s (%.0f ms)", setup.version,
        (unsigned long long)setup.data, setup.mode, setup.fixes, mods->count, mods->hex, now_ms() - start);
}

/** Received text reaches the screen only through this, so it can never end the script string it is put in. */
std::string plain(const uint8_t *p)
{
    std::string out;
    for (int i = 0; i < VERSION_FIELD && p[i]; i++)
        out += std::strchr("0123456789.-abcdefghijklmnopqrstuvwxyz", p[i]) ? char(p[i]) : '?';
    return out;
}

std::string mods_difference(const uint8_t *p)
{
    std::vector<std::string> theirs;
    for (int i = 0; i < p[125]; i++)
        theirs.emplace_back(reinterpret_cast<const char *>(p + HELLO_BASE + i * MOD_ENTRY), MOD_ENTRY);
    auto name = [](const std::string &e) { return clean(e.data(), MOD_NAME); };
    auto lacking = [&](const std::vector<std::string> &from, const std::vector<std::string> &in, const char *who) {
        for (const auto &a : from) {
            bool found = false;
            for (const auto &b : in) {
                if (name(a) != name(b))
                    continue;
                found = true;
                if (a != b)
                    return "the mod " + name(a) + " is a different version";
            }
            if (!found)
                return std::string(who) + " the mod " + name(a);
        }
        return std::string();
    };
    std::string why = lacking(setup.listed, theirs, "only you have");
    if (why.empty())
        why = lacking(theirs, setup.listed, "only the other player has");
    return why.empty() ? "your mods have the same names but different files or order" : why;
}

/** Empty when the two games can play each other. */
std::string difference(const uint8_t *p, size_t size)
{
    uint16_t protocol = size >= 12 ? p[10] | p[11] << 8 : 0;
    if (protocol != PROTOCOL || size < HELLO_BASE || std::memcmp(p + 12, setup.version, VERSION_FIELD))
        return std::string("you have openlom ") + setup.version + " and the other player has " +
               (size >= 12 + VERSION_FIELD ? plain(p + 12) : "another version");
    if (size != HELLO_BASE + size_t(p[125]) * MOD_ENTRY + AUTH)
        return "the other player has a different version of openlom";
    uint64_t their_match = get64(p + 113);
    if (their_match && match_id && their_match != match_id)
        return "this code is for another match";
    if (std::memcmp(p + 49, setup.mods, MOD_HEX))
        return mods_difference(p);
    if (p[44] != setup.mode)
        return "one of you is playing Classic and the other Enhanced";
    if (uint32_t differ = get32(p + 45) ^ setup.fixes) {
#if __has_include("lom_enhanced.h")
        for (lom_fix_id id : LOM_NET_MATCHED)
            if (differ >> id & 1)
                return std::string(setup.fixes >> id & 1 ? "only you have" : "only the other player has") +
                       " the fix: " + lom_fix_describe(id)->title;
#endif
        return "your Fixes switches are not the same";
    }
    if (get64(p + 36) != setup.data)
        return "your game files are not the same";
    return std::string();
}

bool read_header(const std::string &path, std::vector<uint8_t> &m)
{
    return read_file(path, m) && m.size() >= MATCH_HEAD && get32(m.data()) == MATCH_MAGIC &&
           get32(m.data() + 4) == PROTOCOL && m[16] <= 1 && get64(m.data() + MATCH_HEAD - 8) == m.size() - MATCH_HEAD;
}

void take_seat_key(const std::vector<uint8_t> &m)
{
    std::memcpy(seat_key, &m[SEAT_KEY_AT], KEY);
    seat_keyed = true;
}

std::string match_path()
{
    char name[48];
    std::snprintf(name, sizeof name, "/match-%016llx.dat", (unsigned long long)match_id);
    return work + name;
}

/** What a later run needs to take the match up again; renamed into place so a crash leaves the previous turn. */
void keep_match()
{
    if (over || !epoch || epoch_state.empty())
        return;
    std::vector<uint8_t> m;
    put32(m, MATCH_MAGIC);
    put32(m, PROTOCOL);
    put64(m, match_id);
    m.push_back(uint8_t(seat));
    m.push_back(uint8_t(hosting));
    put32(m, term);
    put32(m, epoch);
    put32(m, kept_seed);
    put32(m, kept_hold);
    put64(m, epoch_hash);
    m.push_back(uint8_t(confirmed));
    put32(m, uint32_t(day()));
    m.insert(m.end(), saved_faith, saved_faith + 2);
    m.insert(m.end(), saved_class, saved_class + 2);
    m.insert(m.end(), setup.version, setup.version + VERSION_FIELD);
    put64(m, uint64_t(std::time(nullptr)));
    m.insert(m.end(), match_key, match_key + KEY);
    m.push_back(uint8_t(bound));
    m.insert(m.end(), seat_key, seat_key + KEY);
    char code[CODE_SIZE] = {};
    if (room)
        std::memcpy(code, room, strnlen(room, CODE_SIZE));
    m.insert(m.end(), code, code + CODE_SIZE);
    put64(m, epoch_state.size());
    m.insert(m.end(), epoch_state.begin(), epoch_state.end());
    std::string part = match_path() + ".part";
    static bool warned;
    bool kept = write_file(part, m.data(), m.size()) && SDL_RenamePath(part.c_str(), match_path().c_str());
    if (!kept) {
        SAY("could not keep the match");
        if (!warned)
            message_box("This match could not be saved on this computer, so you may not be able to resume it.");
    }
    warned = !kept;
}

uint64_t hash_game()
{
    std::vector<uint8_t> s;
    return save_to(work + "/netcheck.sav", s) ? hash_save(std::move(s)) : 0;
}

/** A state another computer made is checked as a file before the loader sees it: 1 safe, 0 refused, -1 not written. */
int vet_state(const std::vector<uint8_t> &s)
{
    std::string path = work + "/netincoming.sav";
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
    std::string path = work + "/netstate.sav";
    if (!write_file(path, s.data(), s.size()))
        return false;
    paused() = 0;
    double start = now_ms();
    bool ok = lom_e_load(g_5aa12c, path.c_str()) != 0;
    lom_netmenu_dropped();
    SAY("load took %.1f ms", now_ms() - start);
    if (service) {
        local_player() = seat;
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

void show_own_view()
{
    lom_e_sel_player(g_584ae8x, seat, 1);
    set_battle_rule();
    set_barter_rule();
    was = cur_player();
    /* Selecting is what redraws the party panel; without it the other side's army stays on screen. */
    if (person(seat))
        run_script("nextarmy\n");
    refresh_hud();
    held_hash = hash_game();
}

/** A match between two people ends when either is defeated; the loser's machine says so if the winner cannot see it. */
void end_match(bool won, bool tell_other)
{
    if (over)
        return;
    over = true;
    std::remove(match_path().c_str());
    if (tell_other)
        net.send(LOM_NET_DEFEATED, nullptr, 0);
    frozen = false;
    if (!hosting || !won)
        paused() = 1;
    message_box(won ? "The other player has been defeated. You have won." : "You have been defeated.");
}

std::string counted(int n, const char *one, const char *many)
{
    return std::to_string(n > 0 ? n : 0) + " " + (n == 1 ? one : many);
}

void tell_news()
{
    if (over)
        return;
    if (defeated(seat)) {
        end_match(false, true);
    } else if (defeated(1 - seat)) {
        end_match(true, false);
    } else if (before.parties >= 0 && cur_player() == seat) {
        Forces now = count_forces(seat);
        int parties = before.parties - now.parties, units = before.units - now.units,
            cities = before.cities - now.cities;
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
        before = { -1, -1, -1 };
    }
    held_hash = hash_game();
}

void freeze(bool on)
{
    frozen = on;
    paused() = on || held;
}

/** A host that cannot hear the other player stops, so a player who takes over is never a second host. */
void hold(bool on)
{
    if (held == on)
        return;
    held = on;
    paused() = frozen || held;
    SAY("%s", on ? "waiting for the other player" : "the other player is back");
}

void ack_state(uint64_t h);

void send_state()
{
    std::vector<uint8_t> m;
    put32(m, MAGIC);
    put32(m, epoch);
    put32(m, kept_seed);
    put32(m, kept_hold);
    put32(m, term);
    put64(m, epoch_hash);
    put64(m, epoch_state.size());
    put32(m, offered);
    m.insert(m.end(), epoch_state.begin(), epoch_state.end());
    uint8_t mac[MAC];
    state_mac(m.data(), m.size(), mac);
    m.insert(m.end(), mac, mac + MAC);
    if (m.size() > LOM_NET_MAX_PAYLOAD) {
        static uint32_t told_epoch;
        if (told_epoch != epoch) {
            told_epoch = epoch;
            SAY("state %u is too large to send (%zu bytes)", epoch, m.size());
            ack_state(TOO_LARGE);
            message_box("Your turn is too large to send, so the match cannot go on. The last turn you both had is kept.");
        }
        return;
    }
    if (!net.send(LOM_NET_STATE, m.data(), m.size()))
        SAY("state %u too large or link lost (%zu bytes)", epoch, m.size());
    else
        sent_epoch = epoch;
}

/** Saves, then loads its own save, so sender and receivers are each exactly one load from the bytes sent. */
void disk_trouble(const std::string &notice)
{
    retry_at = std::time(nullptr) + RETRY_SAVE;
    if (!disk_warned) {
        disk_warned = true;
        message_box(notice);
    }
}

void publish()
{
    if (!mine(cur_player()) && !defeated(seat))
    {
        before = count_forces(seat);
        SAY("own forces: %d parties %d units %d cities", before.parties, before.units, before.cities);
    }
    if (!unsent)
        offered = take_offers();
    uint32_t seed = g_573428, hold = *lom_holdrand_ptr();
    double start = now_ms();
    std::vector<uint8_t> s;
    bool saved = save_to(work + "/netstate.sav", s);
    if (saved)
        SAY("save took %.1f ms", now_ms() - start);
    if (!saved || !load_bytes(s)) {
        SAY("could not %s", saved ? "load our own state" : "take a state");
        unsent = true;
        freeze(true);
        disk_trouble("Your turn could not be saved, so it has not been sent yet. Check the free space on this computer. openlom keeps trying.");
        return;
    }
    epoch_state = std::move(s);
    unsent = disk_warned = false;
    g_573428 = kept_seed = seed;
    *lom_holdrand_ptr() = kept_hold = hold;
    epoch++;
    epoch_hash = hash_game();
    resends = 0;
    sent_by_me = true;
    show_own_view();
    freeze(!mine(cur_player()));
    SAY("publish epoch %u day %d player %d size %zu hash %016llx", epoch, day(), cur_player(), epoch_state.size(),
        (unsigned long long)epoch_hash);
    confirmed = false;
    /* A turn too large to send must not replace the last one both players have. */
    if (STATE_HEAD + epoch_state.size() + MAC <= LOM_NET_MAX_PAYLOAD)
        keep_match();
    send_state();
    if (defeated(1 - seat))
        tell_news();
}

void ack_state(uint64_t h)
{
    std::vector<uint8_t> m;
    put32(m, epoch);
    put64(m, h);
    net.send(LOM_NET_ACK, m.data(), m.size());
}

void apply_state(const uint8_t *p, size_t size)
{
    if (size < STATE_HEAD + MAC || get32(p) != MAGIC || get64(p + 28) != size - STATE_HEAD - MAC) {
        SAY("refused a state: bad header");
        return;
    }
    size -= MAC;
    uint8_t mac[MAC];
    state_mac(p, size, mac);
    if (!keyed || !same(mac, p + size, MAC)) {
        SAY("refused a state: not signed with this match's key");
        return;
    }
    uint32_t e = get32(p + 4);
    if (get32(p + 16) != term) {
        SAY("refused a state: from term %u (mine %u)", get32(p + 16), term);
        return;
    }
    if (hosting ? (!frozen || e != epoch + 1) : (e < epoch)) {
        SAY("refused a state: epoch %u out of turn (mine %u)", e, epoch);
        return;
    }
    if (!hosting && e && e == epoch && e == good_epoch) {
        ack_state(epoch_hash);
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
        untaken.assign(p, p + size + MAC);
        disk_trouble("The other player's turn arrived but could not be opened. Check the free space on this computer. openlom keeps trying.");
        return;
    }
    g_573428 = int(kept_seed = get32(p + 8));
    *lom_holdrand_ptr() = kept_hold = get32(p + 12);
    epoch = e;
    sent_by_me = false;
    epoch_hash = get64(p + 20);
    uint32_t their_offers = get32(p + 36);
    epoch_state = std::move(s);
    unsent = disk_warned = false;
    untaken.clear();
    bound = true;
    ready = true;
    uint64_t h = hash_game();
    show_own_view();
    freeze(!mine(cur_player()));
    SAY("applied epoch %u day %d player %d hash %016llx %s", epoch, day(), cur_player(), (unsigned long long)h,
        h == epoch_hash ? "equal" : "MISMATCH");
    ack_state(h);
    if (h != epoch_hash) {
        std::vector<uint8_t> again;
        put32(again, epoch);
        if (resends++ < MAX_RESEND)
            net.send(LOM_NET_RESEND, again.data(), again.size());
        return;
    }
    good_epoch = epoch;
    confirmed = true;
    keep_match();
    if (before.parties < 0 && !mine(cur_player()))
        before = count_forces(seat);
    tell_news();
    if (their_offers && !over)
        message_box("While you waited another lord came to deal with you. Nothing was agreed.");
}

void set_computer(int player, bool computer)
{
    std::string p = std::to_string(player);
    if (!computer) {
        run_script(p + " 0 setplayeraistatus\n");
        return;
    }
    run_script(p + " 1 setplayeraistatus turnaidict begin " + p + " dup attach_turnai_brain attach_playbook end\n");
    if (cur_player() == player)
        lom_e_restart_brain(g_5aa12c + PLAYERS + player * STRIDE + BRAIN);
}

/**
 * The computer takes the other side and the match stays open: they get the side back if they join again. A guest
 * doing this becomes the host under a new term.
 */
bool carry_on(const char *notice)
{
    if (!hosting) {
        if (!load_bytes(epoch_state)) {
            SAY("could not load the last state");
            return false;
        }
        hosting = true;
        term++;
    }
    sent_by_me = returning = held = unsent = false;
    untaken.clear();
    leaving = 0;
    before = { -1, -1, -1 };
    set_computer(1 - seat, true);
    away = true;
    freeze(false);
    show_own_view();
    keep_match();
    message_box(notice);
    return true;
}

/** By hand: on the guest once the host is gone, on the host once the guest is. */
void take_over()
{
    if (fighting) {
        take_wanted = true;
        return;
    }
    if (peer || over || away || epoch_state.empty()) {
        SAY("cannot take over%s", peer ? " while the other player is connected" : "");
        return;
    }
    if (!hosting) {
        if (carry_on("The host has gone. You are now the host, and the computer plays for them until they return."))
            SAY("host now, term %u", term);
    } else {
        SAY("the computer plays for the other player");
        carry_on("The computer now plays for the other player until they return.");
    }
}

/** A newer host exists: drop this one's game, which may have moves they never saw, and take theirs. */
void demote()
{
    hosting = false;
    held = false;
    epoch = sent_epoch = good_epoch = 0;
    epoch_state.clear();
    sent_by_me = away = returning = false;
    leaving = 0;
    before = { -1, -1, -1 };
    if (ready)
        freeze(true);
    SAY("the other machine is the host now; joining as a guest");
}

void greet(bool ask)
{
    std::vector<uint8_t> m;
    put32(m, term);
    put32(m, epoch);
    m.push_back(uint8_t(hosting | ready << 1 | away << 2 | fighting << 3));
    m.push_back(ask);
    m.push_back(PROTOCOL);
    m.push_back(PROTOCOL >> 8);
    m.insert(m.end(), setup.version, setup.version + VERSION_FIELD);
    put64(m, setup.data);
    m.push_back(setup.mode);
    put32(m, setup.fixes);
    m.insert(m.end(), setup.mods, setup.mods + MOD_HEX);
    put64(m, match_id);
    m.push_back(uint8_t(mine_seat.faith));
    m.push_back(uint8_t(mine_seat.cls | mine_seat.level << 4));
    m.push_back(uint8_t(mine_seat.ready | started << 1 | resuming << 2));
    m.push_back(uint8_t(seat));
    m.push_back(uint8_t(setup.listed.size()));
    for (const auto &entry : setup.listed)
        m.insert(m.end(), entry.begin(), entry.end());
    if (hosting && !keyed) {
        random_bytes(match_key);
        keyed = true;
    }
    if (!(my_nonce[0] | my_nonce[1] | my_nonce[2] | my_nonce[3]))
        random_bytes(my_nonce);
    m.insert(m.end(), my_nonce, my_nonce + KEY);
    m.insert(m.end(), their_nonce, their_nonce + KEY);
    uint8_t mine_proof[MAC] = {}, none[KEY] = {};
    if (keyed)
        proof(seat, their_nonce, my_nonce, mine_proof);
    m.insert(m.end(), mine_proof, mine_proof + MAC);
    bool give = hosting && !bound;
    m.push_back(uint8_t(give));
    m.insert(m.end(), give ? match_key : none, (give ? match_key : none) + KEY);
    net.send(LOM_NET_HELLO, m.data(), m.size());
}

/** Names this install to the room service, so that reconnecting does not look like a second player. */
const char *seat_token()
{
    static std::string token;
    if (token.empty()) {
        std::string path = work + "/netseat.dat";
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
    service = nullptr;
    held = false;
    freeze(false);
}

/** Only someone already in this match is offered the seat; anyone else is just refused. */
void seat_lost(int why)
{
    net.close();
    linked = peer = greeted = false;
    if (over)
        return;
    if (lobby && !lobby_hosting && why == LOM_NET_SEAT_TAKEN && seat == 1) {
        seat = 0;
        hosting = false;
        lost = 0;
        return;
    }
    if (lobby) {
        lom_netplay_leave(false);
        refusal = "someone is already playing that side of this match";
        return;
    }
    bool was_frozen = frozen, was_held = held;
    held = false;
    freeze(false);
    if (why == LOM_NET_SEAT_TAKEN && epoch && !move_seat) {
        SAY("seat taken; asking whether to move it here");
        run_script("\"Your side of this match is being played on another computer. Move it to this one?\" "
                   "storydict begin {open_diplomatic_confirmation_dialog}exec end {1}{0}ifelse setautocalcshouldbeusedproc\n");
        const ScriptSlot &v = lom_autocalc_should_proc;
        bool yes = (v.tag & 0xff) == 1 ? v.i == 1 : (v.tag & 0xff) == 2 && (v.i >> 8) == 1;
        set_battle_rule();
        if (yes) {
            SAY("moving the seat here");
            move_seat = true;
            lost = 0;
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
    matched = false;
    if (said == why)
        return;
    said = why;
    SAY("refused the other player: %s", why.c_str());
    if (!hosting) {
        refused = true;
        freeze(false);
    }
    refusal = why;
    if (!lobby)
        message_box("You cannot play together: " + why + ". Set both games the same, then resume the match.");
}

/** A guest rejoining a match it has a copy of proves itself with that copy's key. */
void take_kept_key()
{
    std::vector<uint8_t> m;
    if (match_id && read_header(match_path(), m)) {
        std::memcpy(match_key, &m[59 + VERSION_FIELD], KEY);
        keyed = true;
        take_seat_key(m);
    }
}

void heard_hello(const uint8_t *p, size_t size)
{
    std::string why = difference(p, size);
    if (!why.empty()) {
        if (size > 9 && p[9])
            greet(false);
        if (fighting)
            return;
        refuse(why);
        return;
    }
    if (!match_id)
        match_id = get64(p + 113);
    if (!hosting && !keyed)
        take_kept_key();
    const uint8_t *a = p + size - AUTH;
    if (!hosting && !keyed && a[2 * KEY + MAC]) {
        std::memcpy(match_key, a + 2 * KEY + MAC + 1, KEY);
        keyed = true;
    }
    bool fresh = !same(a, their_nonce, KEY);
    std::memcpy(their_nonce, a, KEY);
    bool answers = same(a + KEY, my_nonce, KEY);
    uint8_t expected[MAC];
    proof(p[124] & 1, my_nonce, their_nonce, expected);
    if (!keyed || !answers || (p[124] & 1) == seat || !same(expected, a + 2 * KEY, MAC)) {
        matched = false;
        if (fresh || p[9])
            greet(false);
        /* They have seen this connection's number, so they are not merely early: they do not hold the key. */
        if (answers && (bound || (keyed && !hosting)) && !fighting)
            refuse("the other computer does not have this match");
        return;
    }
    matched = true;
    refusal.clear();
    said.clear();
    their_seat = { p[121] & 7, (p[122] & 15) % 3, (p[123] & 1) != 0, (p[122] >> 4) % 3 };
    if (lobby && !lobby_hosting) {
        resuming = p[123] & 4;
        if (!ready && !creating) {
            seat = 1 - (p[124] & 1);
            hosting = false;
            if (p[123] & 2)
                started = true;
        }
    }
    uint32_t their_term = get32(p), their_epoch = get32(p + 4);
    bool they_host = p[8] & 1, they_ready = p[8] & 2;
    their_fighting = p[8] & 8;
    /* They are here, so a goodbye still waiting out this battle is out of date. */
    waiting.erase(std::remove_if(waiting.begin(), waiting.end(), [](const auto &w) { return w.first == LOM_NET_BYE; }),
                  waiting.end());
    if (fighting) {
        if (p[9] || fresh)
            greet(false);
        return;
    }
    if (their_term > term || (their_term == term && they_host && hosting && seat == 1)) {
        if (hosting)
            demote();
        term = their_term;
    } else if (term > their_term && !hosting) {
        hosting = true;
    }
    if (p[9] || fresh)
        greet(false);
    if (their_term != term)
        return;
    greeted = true;
    hold(false);
    /* A newer turn, or the computer on this side, means the turn on screen is no longer this player's to play. */
    if (!hosting && they_host && (their_epoch > epoch || (p[8] & 4)) && ready && !frozen)
        freeze(true);
    if (hosting && !they_host && they_ready) {
        if (away)
            returning = true;
        else if (ready && epoch_state.empty() && !unsent)
            publish();
        else if (their_epoch < epoch && sent_epoch != epoch)
            send_state();
    } else if (!hosting && they_host && sent_by_me && their_epoch < epoch && sent_epoch != epoch) {
        send_state();
    }
}

void lost_peer()
{
    peer = greeted = returning = matched = their_fighting = false;
    std::memset(my_nonce, 0, KEY);
    std::memset(their_nonce, 0, KEY);
    sent_epoch = 0;
    if (hosting && epoch && !away && !over && !fighting)
        hold(true);
}

/** The link can stay up after the other machine has gone, so silence is what counts; the host gives up first. */
void heartbeat()
{
    time_t now = std::time(nullptr);
    bool switched = take_rules();
    static bool told;
    if (told != fighting) {
        told = fighting;
        switched = true;
        SAY("%s", fighting ? "in a battle" : "the battle is over");
    }
    if (met && (switched || now - beat >= BEAT)) {
        beat = now;
        greet(switched);
    }
    /* The creator's seat is kept from the start; the guest's once the match is theirs, so a lobby place stays open. */
    if (linked && (seat == 0 || bound) && now - seat_kept >= BEAT) {
        seat_kept = now;
        net.send(LOM_NET_KEEP_SEAT, seat_key, KEY);
    }
    static uint32_t late_epoch, late_told;
    static time_t late_since;
    if (!sent_by_me || confirmed || !peer || over || fighting || their_fighting) {
        late_since = 0;
    } else if (!late_since || late_epoch != epoch) {
        late_epoch = epoch;
        late_since = now;
    } else if (now - late_since > CONFIRM_PATIENCE && late_told != epoch) {
        late_told = epoch;
        message_box("Your friend's game has not confirmed your turn. If it stays like this, both of you should leave the game and use Resume.");
    }
    if (peer && now - heard_at > (hosting ? HOST_PATIENCE : GUEST_PATIENCE)) {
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
        seat_event = type;
    if (refused || seat_event)
        return;
    if (type >= LOM_NET_STATE && type < LOM_NET_HELLO && !matched && !replaying) {
        SAY("ignored message type %d from a player not yet checked", type);
        return;
    }
    if (type >= LOM_NET_STATE && type <= LOM_NET_HELLO && !replaying) {
        heard_at = std::time(nullptr);
        if (!peer) {
            SAY("peer heard again");
            peer = true;
            sent_epoch = 0;
            greet(true);
        }
    }
    if (fighting && (type == LOM_NET_STATE || type == LOM_NET_RESEND || type == LOM_NET_BYE || type == LOM_NET_DEFEATED)) {
        if (waiting.size() >= 4)
            waiting.erase(waiting.begin());
        waiting.emplace_back(type, std::vector<uint8_t>(p, p + size));
        return;
    }
    if (type == LOM_NET_PEER_UP && !size) {
        if (!peer)
            heard_at = std::time(nullptr);
        peer = met = true;
        sent_epoch = 0;
        move_seat = false;
        SAY("peer up");
        greet(true);
    } else if ((type == LOM_NET_PEER_DOWN || type == LOM_NET_SEAT_CHANGED) && !size) {
        SAY("peer down");
        lost_peer();
    } else if (type == LOM_NET_HELLO) {
        heard_hello(p, size);
    } else if (type == LOM_NET_ROUTE && !size) {
        tell_address = !told_address;
    } else if (type == LOM_NET_BYE && !size) {
        if (!over && !epoch_state.empty())
            carry_on("The other player has left. The computer plays for them until they return.");
    } else if (type == LOM_NET_DEFEATED && !size) {
        end_match(true, false);
    } else if (type == LOM_NET_STATE) {
        apply_state(p, size);
    } else if (type == LOM_NET_ACK && size == 12 && get64(p + 4) <= TOO_LARGE) {
        if (get64(p + 4) == REFUSED && get32(p) == epoch) {
            SAY("the other player could not open epoch %u", epoch);
            message_box("Your friend's game could not open your turn, so the match cannot go on. Leave the game; it stays in Resume.");
        } else if (get64(p + 4) == TOO_LARGE && get32(p) == epoch + 1) {
            SAY("the other player's turn is too large to send");
            message_box("Your friend's turn is too large to send, so the match cannot go on. The last turn you both had is kept.");
        }
    } else if (type == LOM_NET_ACK && size == 12) {
        if (get32(p) == epoch) {
            SAY("peer epoch %u hash %016llx %s", epoch, (unsigned long long)get64(p + 4),
            get64(p + 4) == epoch_hash ? "equal" : "MISMATCH");
            if (get64(p + 4) == epoch_hash && !confirmed) {
                bound = true;
                confirmed = true;
                keep_match();
            }
        }
    } else if (type == LOM_NET_RESEND && size == 4 && hosting && get32(p) == epoch && !epoch_state.empty()) {
        SAY("resending epoch %u", epoch);
        send_state();
    } else {
        SAY("refused message type %d size %zu", type, size);
    }
}

std::string pending_script;

void command()
{
    char line[512] = "";
    FILE *f = control ? std::fopen(control, "r") : nullptr;
    if (!f)
        return;
    if (!std::fgets(line, sizeof line, f))
        line[0] = 0;
    std::fclose(f);
    unlink(control);
    if (!std::strncmp(line, "ready", 5)) {
        wanted = true;
    } else if (!std::strncmp(line, "poke", 4)) {
        (*reinterpret_cast<int *>(g_5aa12c + 32140))++;
        SAY("poked: day is now %d", day());
    } else if (!std::strncmp(line, "run ", 4)) {
        line[std::strcspn(line, "\n")] = 0;
        pending_script = line + 4;
    } else if (!std::strncmp(line, "leave", 5)) {
        net.send(LOM_NET_BYE, nullptr, 0);
        SAY("left the game");
        service = nullptr;
    } else if (!std::strncmp(line, "takeover", 8) && ready) {
        take_over();
    } else if (!std::strncmp(line, "drop", 4)) {
        net.close();
        linked = false;
        lost = std::time(nullptr);
        SAY("dropped the connection");
        lost_peer();
#ifdef LOM_RTC
    } else if (!std::strncmp(line, "undirect", 8)) {
        lom_net_rtc_undirect();
        SAY("direct connection dropped for a test");
#endif
    } else if (!std::strncmp(line, "hash", 4)) {
        SAY("hash epoch %u now %016llx day %d player %d", epoch, (unsigned long long)hash_game(), day(), cur_player());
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
    if (resume_path.empty() || !read_file(resume_path, m))
        return false;
    const uint8_t *p = m.data();
    if (m.size() < MATCH_HEAD || get32(p) != MATCH_MAGIC || get32(p + 4) != PROTOCOL || p[16] > 1 ||
        get64(p + MATCH_HEAD - 8) != m.size() - MATCH_HEAD) {
        SAY("the kept match cannot be read");
        return false;
    }
    if (std::memcmp(p + 51, setup.version, VERSION_FIELD)) {
        SAY("the kept match is from openlom %s", plain(p + 51).c_str());
        return false;
    }
    std::vector<uint8_t> state(m.begin() + MATCH_HEAD, m.end());
    seat = p[16];
    told_address = true;
    hosting = as_host;
    if (vet_state(state) != 1 || !load_bytes(state)) {
        SAY("the kept match would not load");
        return false;
    }
    match_id = get64(p + 8);
    std::memcpy(match_key, p + 59 + VERSION_FIELD, KEY);
    keyed = true;
    bound = p[59 + VERSION_FIELD + KEY];
    take_seat_key(m);
    term = get32(p + 18);
    epoch = good_epoch = get32(p + 22);
    g_573428 = int(kept_seed = get32(p + 26));
    *lom_holdrand_ptr() = kept_hold = get32(p + 30);
    epoch_hash = get64(p + 34);
    confirmed = p[42];
    std::memcpy(saved_faith, p + 47, 2);
    std::memcpy(saved_class, p + 49, 2);
    sent_by_me = !confirmed;
    epoch_state = std::move(state);
    away = hosting && !person(1 - seat);
    show_own_view();
    freeze(!mine(cur_player()));
    if (hosting && !away)
        hold(true);
    SAY("resumed the match as %s, side %d, term %u epoch %u day %d player %d", hosting ? "host" : "guest", seat, term,
        epoch, day(), cur_player());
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
    take_setup();
    if (resume && resume_path.empty() && !from_menu)
        resume_path = newest_match();
    if (resume && take_up_match(hosting))
        return;
    if (resume && hosting) {
        message_box("This match could not be opened. It is still in Resume and has not been changed.");
        lom_netplay_leave(false);
        return;
    }
    if (hosting) {
        std::random_device r;
        if (!match_id)
            match_id = uint64_t(r()) << 32 | r() | 1;
        make_second_seat_human();
    } else {
        local_player() = seat;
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
    std::snprintf(path, sizeof path, "%s/t%d.sav", trace_dir, n);
    uint32_t seed = g_573428, hold = *lom_holdrand_ptr();
    double start = now_ms();
    int ok = lom_e_save(g_5aa12c, path);
    SAY("save took %.1f ms", now_ms() - start);
    SAY("turn %d day %d player %d tick %d gamerand %u holdrand %u saved %d", n++, last_day, last_player, g_583560, seed,
        hold, ok);
    if (reload_test && last_player == 0 && n > 1) {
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
    lom_net_seat first = lobby_hosting ? mine_seat : their_seat, second = lobby_hosting ? their_seat : mine_seat;
    int host_side = lobby_hosting ? seat : 1 - seat;
    if (resuming && lobby_hosting) {
        first = { saved_faith[0], saved_class[0], true };
        second = { saved_faith[1], saved_class[1], true };
    } else {
        if (host_side == 1)
            std::swap(first, second);
        saved_faith[0] = uint8_t(first.faith);
        saved_faith[1] = uint8_t(second.faith);
        saved_class[0] = uint8_t(first.cls);
        saved_class[1] = uint8_t(second.cls);
    }
    std::string own = std::string("/user_champion_type ") + CLASSES[saved_class[seat]] + " def /user_faith_type " +
                      FAITHS[saved_faith[seat]] + " def";
    auto leader = [&](int player) {
        return std::to_string(player) + " pikfaithdict begin leader_unit_type_dict " + CLASSES[saved_class[player]] +
               " get " + FAITHS[saved_faith[player]] + " get end setleaderunittype\n";
    };
    SAY("making the world");
    creating = true;
    people = 2;
    run_script("userdict begin /custom_game 0 def /scenario_game 0 def /easter 0 def " + own +
               " end\nnewdlg closeifopen\n" + std::to_string(first.level) +
               " setdifficultylevel\nresetnetworking 8 newgame\n" + leader(0) + leader(1) +
               "1 selectscenario startgame\n");
    creating = false;
    wanted = true;
    SAY("world made");
}

void step()
{
    if (trace_dir)
        trace();
    if (!service)
        return;
    if (lom_files_confine_match(work.c_str(), 1) != LOM_OK) {
        SAY("cannot confine file access; leaving");
        lom_netplay_leave(false);
        return;
    }
    fighting = ready && battle_on();
    command();
    if (!service)
        return;
    if (lobby && started && !creating && !ready && !wanted)
        create_game();
    if (!ready && !creating && wanted && day() > 0 && on_adventure_map()) {
        ready = true;
        SAY("in a game, seat %d", seat);
        start_match();
        if (!service)
            return;
        lobby = false;
        if (hosting && from_menu && !epoch && epoch_state.empty())
            freeze(true);
        if (peer)
            greet(true);
    }
    if (!ready && !lobby)
        return;
    if (!linked && std::time(nullptr) - lost >= 3) {
        if (!seat_keyed) {
            random_bytes(seat_key);
            seat_keyed = true;
        }
        std::string who = std::string(seat_token()) + "&k=";
        for (uint8_t b : seat_key) {
            char hex[3];
            std::snprintf(hex, sizeof hex, "%02x", b);
            who += hex;
        }
        linked = net.open(service, room, seat, who.c_str(), move_seat);
        SAY("link %s", linked ? "opening" : "failed");
        if (!linked)
            lost = std::time(nullptr);
    }
    bool alive = !linked || net.poll(on_message);
    if (seat_event && !fighting) {
        int why = seat_event;
        seat_event = 0;
        seat_lost(why);
        return;
    }
    if (linked && !alive) {
        SAY("link lost");
        net.close();
        linked = false;
        lost = std::time(nullptr);
        lost_peer();
    }
    if (refused || (!linked && !away))
        return;
    heartbeat();
    if (!ready || fighting)
        return;
    while (!waiting.empty() && !fighting) {
        auto next = std::move(waiting.front());
        waiting.erase(waiting.begin());
        /* It passed the player check when it arrived; that player may have gone since. */
        replaying = true;
        on_message(next.first, next.second.data(), next.second.size());
        replaying = false;
        fighting = battle_on();
    }
    if (take_wanted) {
        take_wanted = false;
        take_over();
    }
    if (hosting && epoch && greeted == false && !peer && !away && !over)
        hold(true);
    /* The game turns the screen to whoever is due, as for people at one machine; this machine only ever shows its own side. */
    if (hosting && ready && !frozen && current_user() != seat)
        show_own_view();
    if (cur_player() != was) {
        bool arrived = was >= 0 && !frozen && epoch && mine(cur_player()) && person(cur_player());
        was = cur_player();
        SAY("turn: day %d player %d", day(), was);
        if (arrived && away && was == seat) {
            publish();
            return;
        }
        if (arrived)
            show_own_view();
    }
    if (over || held)
        return;
    if (tell_address && !away && !frozen && mine(cur_player()) && person(cur_player())) {
        tell_address = false;
        told_address = true;
        message_box("You are connected directly, so the other player can see your internet address.");
    }
    if (returning && cur_player() == seat) {
        returning = away = false;
        set_computer(1 - seat, false);
        publish();
        return;
    }
    if (epoch && defeated(seat)) {
        end_match(false, true);
        return;
    }
    if (unsent || !untaken.empty()) {
        if (std::time(nullptr) < retry_at || leaving)
            return;
        if (unsent) {
            publish();
        } else {
            std::vector<uint8_t> m = std::move(untaken);
            untaken.clear();
            apply_state(m.data(), m.size());
        }
        return;
    }
    bool other_died = hosting && epoch && !frozen && defeated(1 - seat);
    bool due = !frozen && epoch && !mine(cur_player()) && (!hosting || person(cur_player()));
    if (leaving) {
        if (++leaving > 3) {
            leaving = 0;
            publish();
        }
        return;
    }
    if (due || other_died) {
        leaving = 1;
        if (!hosting)
            freeze(true);
        return;
    }
    time_t now = std::time(nullptr);
    if (frozen && epoch && now - checked >= 3) {
        checked = now;
        uint64_t h = hash_game();
        if (h && h != held_hash && resends++ < MAX_RESEND) {
            SAY("drift: epoch %u is %016llx, should be %016llx; reloading the held state", epoch,
                (unsigned long long)h, (unsigned long long)held_hash);
            bool ok = load_bytes(epoch_state);
            uint64_t want = held_hash;
            show_own_view();
            freeze(true);
            h = held_hash;
            held_hash = want;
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
            return lom_netmenu_typing() || ((frozen || held) && !fighting);
        if (type >= 0x400 && type < 0x500)
            return (frozen || held) && !fighting && !lom_netmenu_panel();
        return 0;
    }
    if (!inside) {
        inside = true;
        step();
        lom_netmenu_step();
        inside = false;
        if (!pending_script.empty()) {
            std::string path;
            path.swap(pending_script);
            SAY("run %s", path.c_str());
            lom_e_run(g_5a7b78, path.c_str());
        }
    }
    return 0;
}

/** Two for as long as a match made in the menus lasts, so that its scripts treat both seats as people. */
void net_numcomputers(GameScript *vm)
{
    if (people == 1) {
        op_numcomputers(vm);
        return;
    }
    /* The operator reads one count from the network object; an object full of that count answers it. */
    static int two[1024];
    std::fill(two, two + 1024, people);
    void *kept = g_5d1e84;
    g_5d1e84 = two;
    op_numcomputers(vm);
    g_5d1e84 = kept;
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
    reached_at = now_ms();
    lom_netplay_leave(false);
    lom_netplay_dir();
    code_text = code;
    const char *url = std::getenv("LOM_NET_SERVICE");
    service = url && *url ? url : LOM_NET_DEFAULT_SERVICE;
    room = code_text.c_str();
#ifdef LOM_RTC
    lom_net_rtc_hide = hide;
#endif
    from_menu = lobby = true;
    lost = 0;
}

}

const std::string &lom_netplay_dir()
{
    if (work.empty()) {
        const char *dir = SDL_getenv("LOM_USER_DIR");
        if (dir && *dir) {
            work = dir;
        } else if (char *pref = SDL_GetPrefPath("lom-native", "Lords of Magic")) {
            work = pref;
            SDL_free(pref);
            work.pop_back();
        } else {
            work = ".";
        }
        work += "/netplay";
        SDL_CreateDirectory(work.c_str());
    }
    return work;
}

lom_net_view lom_netplay_view()
{
    lom_net_view v = {};
    v.from_menu = from_menu;
    v.online = service != nullptr;
    v.lobby = lobby;
    v.creating = creating || (lobby && started);
    v.peer = peer;
    v.matched = peer && matched;
#ifdef LOM_RTC
    v.direct = lom_net_rtc_direct();
#endif
    v.hosting = lobby ? lobby_hosting : hosting;
    v.held = held;
    v.away = away;
    v.fighting = fighting;
    v.their_battle = peer && their_fighting;
    v.resuming = resuming;
#ifdef LOM_RTC
    if (!service || lom_net_rtc_up() || v.direct)
        reached_at = now_ms();
    v.cut = now_ms() - reached_at > 8000;
#endif
    v.in_game = ready;
    v.my_turn = over || (ready && !frozen && !held && (!hosting || mine(cur_player())));
    // The guest's last state predates the computer turns, so the host's next turn is a day later.
    v.day = lobby ? int(saved_day) : day() + (seat == 1 && cur_player() > 1 ? 1 : 0);
    v.mine = mine_seat;
    v.theirs = their_seat;
    v.code = code_text;
    v.refusal = refusal;
    return v;
}

bool lom_netplay_host(const std::string &code, const std::string &saved, lom_net_seat mine, bool hide)
{
    std::vector<uint8_t> m;
    if (!saved.empty() && !read_header(saved, m))
        return false;
    begin(code, hide);
    lobby_hosting = hosting = true;
    seat = 0;
    mine_seat = mine;
    if (!saved.empty()) {
        resume = resuming = true;
        resume_path = saved;
        seat = m[16];
        match_id = get64(&m[8]);
        saved_day = get32(&m[43]);
        std::memcpy(saved_faith, &m[47], 2);
        std::memcpy(saved_class, &m[49], 2);
        std::memcpy(match_key, &m[59 + VERSION_FIELD], KEY);
        keyed = true;
        bound = m[59 + VERSION_FIELD + KEY];
        take_seat_key(m);
        mine_seat = { saved_faith[seat], saved_class[seat], true };
    }
    take_setup();
    return true;
}

bool lom_netplay_join(const std::string &code, lom_net_seat mine, bool hide)
{
    begin(code, hide);
    lobby_hosting = hosting = false;
    seat = 1;
    mine_seat = mine;
    /* A copy of the match brought from another computer carries the secret that moves the seat here. */
    for (const auto &kept : lom_netplay_saved()) {
        std::vector<uint8_t> m;
        if (read_header(kept.path, m) && code == std::string(reinterpret_cast<const char *>(&m[CODE_AT]), strnlen(reinterpret_cast<const char *>(&m[CODE_AT]), CODE_SIZE))) {
            take_seat_key(m);
            break;
        }
    }
    take_setup();
    return true;
}

void lom_netplay_choose(lom_net_seat mine)
{
    mine_seat = mine;
    if (peer)
        greet(false);
}

bool lom_netplay_start()
{
    if (!lobby || !lobby_hosting || !peer || !matched || !their_seat.ready)
        return false;
    if (!resuming && their_seat.faith == mine_seat.faith)
        return false;
    started = true;
    greet(false);
    return true;
}

/** Ends the session; the kept match stays, so it can be resumed. */
void lom_netplay_leave(bool tell)
{
    if (!work.empty())
        lom_files_confine_match(work.c_str(), 0);
    if (tell && service && ready)
        net.send(LOM_NET_BYE, nullptr, 0);
    if (linked)
        net.close();
    if (ready) {
        run_script("userdict /lombarterproc known{userdict /lombarterproc get setbarterproc}if\n");
        paused() = 0;
    }
    service = room = nullptr;
    linked = peer = ready = frozen = wanted = sent_by_me = over = held = greeted = away = returning = false;
    tell_address = told_address = matched = refused = resume = confirmed = move_seat = met = keyed = bound = false;
    std::memset(match_key, 0, KEY);
    std::memset(seat_key, 0, KEY);
    seat_keyed = false;
    seat_kept = 0;
    std::memset(my_nonce, 0, KEY);
    std::memset(their_nonce, 0, KEY);
    lobby = lobby_hosting = started = creating = resuming = from_menu = false;
    people = 1;
    match_id = 0;
    seat_event = 0;
    offered = term = sent_epoch = epoch = good_epoch = kept_seed = kept_hold = saved_day = 0;
    epoch_hash = held_hash = 0;
    epoch_state.clear();
    resends = leaving = 0;
    unsent = disk_warned = false;
    untaken.clear();
    retry_at = 0;
    was = -1;
    before = { -1, -1, -1 };
    lost = beat = heard_at = checked = 0;
    said.clear();
    refusal.clear();
    code_text.clear();
    resume_path.clear();
    mine_seat = their_seat = {};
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
    std::vector<uint8_t> m;
    if (!read_header(path, m))
        return "This match cannot be read by this openlom. It has been kept.";
    char mine[VERSION_FIELD] = {};
    std::snprintf(mine, sizeof mine, "%s", LOM_VERSION_STRING);
    if (std::memcmp(&m[51], mine, VERSION_FIELD))
        return "This match needs openlom " + plain(&m[51]) + ". It has been kept.";
    if (vet_state(std::vector<uint8_t>(m.begin() + MATCH_HEAD, m.end())) != 1)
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
        std::vector<uint8_t> m;
        if (!read_header(path, m))
            continue;
        int side = m[16];
        long long when = (long long)get64(&m[51 + VERSION_FIELD]);
        found.push_back({ when, { path, m[47 + side], m[47 + 1 - side], int(get32(&m[43])), when } });
    }
    SDL_free(names);
    std::sort(found.begin(), found.end(), [](const auto &a, const auto &b) { return a.first > b.first; });
    std::vector<lom_net_saved> out;
    for (auto &f : found)
        out.push_back(f.second);
    return out;
}

void lom_netplay_delete(const std::string &path) { std::remove(path.c_str()); }

void lom_netplay_run(const std::string &script) { run_script(script); }

namespace {

struct Install {
    Install()
    {
        take_numcomputers();
        trace_dir = std::getenv("LOM_NET_TRACE");
        reload_test = std::getenv("LOM_NET_RELOAD") != nullptr;
        control = std::getenv("LOM_NET_CONTROL");
        room = std::getenv("LOM_NET_ROOM");
        const char *dir = std::getenv("LOM_USER_DIR");
        /* A room in the environment is a match set up without the menus, as the test runs do. */
        if (room && dir) {
            work = std::string(dir) + "/netplay";
            SDL_CreateDirectory(work.c_str());
            service = std::getenv("LOM_NET_SERVICE");
            if (!service)
                service = LOM_NET_DEFAULT_SERVICE;
            const char *s = std::getenv("LOM_NET_SEAT");
            seat = s && !std::strcmp(s, "1");
            hosting = seat == 0;
            const char *again = std::getenv("LOM_NET_RESUME");
            if (again) {
                resume = true;
                hosting = !std::strcmp(again, "host");
            }
        }
        lom_netplay_install_menu();
        lom_net_hook_ref = hook;
    }
} install;
}
