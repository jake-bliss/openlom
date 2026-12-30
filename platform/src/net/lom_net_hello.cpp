#include "lom_net_hello.h"
#include "lom_platform.h"
extern "C" {
#include "../mods/mods.h"
}
#include "lom_version.h"
#if __has_include("lom_enhanced.h")
#include "lom_enhanced.h"
#include "lom_net_rules.h"
#endif

#include <SDL3/SDL_stdinc.h>
#include <algorithm>
#include <cstdio>
#include <cstring>

static void mix(uint64_t &h, const void *data, size_t n)
{
    const uint8_t *p = static_cast<const uint8_t *>(data);
    for (size_t i = 0; i < n; i++)
        h = (h ^ p[i]) * 1099511628211ull;
}

static void mix_file(uint64_t &h, const std::string &path, const std::string &name)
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
static void mix_folder(uint64_t &h, const std::string &dir, int depth)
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

Shelved (*lom_net_shelf)(const std::string &id);

/** A version as sent: digits and dots, or nothing. */
static std::string digits(const char *p, size_t max)
{
    std::string out;
    for (size_t i = 0; i < max && p[i]; i++) {
        if (!((p[i] >= '0' && p[i] <= '9') || p[i] == '.'))
            return std::string();
        out += p[i];
    }
    return out;
}

/** An id as received: one that could name a mod folder here, or nothing. */
static std::string ident(const uint8_t *p)
{
    char id[MOD_ID + 1] = {};
    std::memcpy(id, p, MOD_ID);
    return lom_mod_id_ok(id) ? std::string(id) : std::string();
}

bool take_rules(Setup &setup)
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

void take_setup(Setup &setup)
{
    std::snprintf(setup.version, sizeof setup.version, "%s", LOM_VERSION_STRING);
    double start = now_ms();
    setup.data = 1469598103934665603ull;
    mix_file(setup.data, "gs.mpq", "gs.mpq");
    mix_file(setup.data, "imp.mpq", "imp.mpq");
    mix_folder(setup.data, "gs", 0);
    take_rules(setup);
    const lom_mods_print *mods = lom_mods_fingerprint();
    std::memcpy(setup.mods, mods->hex, MOD_HEX);
    setup.files = mods->files ? mods->files : "";
    setup.listed.clear();
    for (int i = 0; i < mods->count && i < MODS_SENT; i++) {
        ModSeen m = {};
        m.id = mods->mods[i].id;
        m.version = digits(mods->mods[i].version, std::strlen(mods->mods[i].version));
        std::memcpy(m.hash, mods->mods[i].hash, MOD_HASH);
        setup.listed.push_back(m);
    }
    SAY("setup: version %s data %016llx mode %u fixes %08x mods %d %.16s (%.0f ms)", setup.version,
        (unsigned long long)setup.data, setup.mode, setup.fixes, mods->count, mods->hex, now_ms() - start);
}

std::string plain(const uint8_t *p)
{
    std::string out;
    for (int i = 0; i < VERSION_FIELD && p[i]; i++)
        out += std::strchr("0123456789.-abcdefghijklmnopqrstuvwxyz", p[i]) ? char(p[i]) : '?';
    return out;
}

/* Filled from a static constructor in another file, which may run before this file's strings are made. */
static std::string &borrowed() { static std::string s; return s; }
static std::string &carried() { static std::string s; return s; }
static bool following, restarted;

static void set_env(const char *value)
{
    if (value)
        SDL_setenv_unsafe("LOM_ENHANCED", value, 1);
    else
        SDL_unsetenv_unsafe("LOM_ENHANCED");
}

/* The switches are read while LOM_ENHANCED holds them and the variable is put back at once, so no later start inherits it. */
static void borrow(const std::string &value)
{
#if __has_include("lom_enhanced.h")
    const char *now = SDL_getenv("LOM_ENHANCED");
    std::string own = now ? now : "";
    const bool had = now != nullptr;
    set_env(value.c_str());
    lom_fix_reload();
    lom_mode_get();
    set_env(had ? own.c_str() : nullptr);
    borrowed() = value;
    following = true;
#endif
}

void follow_host(uint8_t mode, uint32_t fixes)
{
#if __has_include("lom_enhanced.h")
    /* A list of names is what LOM_ENHANCED takes: those are on and every other switch off, so ours that stay local are named too. */
    std::string value = mode ? "" : "classic";
    if (mode) {
        for (lom_fix_id id : LOM_NET_MATCHED)
            if (fixes >> id & 1)
                value += std::string(lom_fix_describe(id)->name) + ",";
        for (lom_fix_id id : LOM_NET_LOCAL)
            if (lom_fix_choice(id))
                value += std::string(lom_fix_describe(id)->name) + ",";
        if (value.empty())
            value = "none";
    }
    borrow(value);
#endif
}

bool stop_following()
{
    if (!following)
        return false;
    following = false;
#if __has_include("lom_enhanced.h")
    lom_fix_reload();
#endif
    return restarted;
}

void follow_into_restart(uint8_t mode, uint32_t fixes)
{
    follow_host(mode, fixes);
    if (!following)
        return;
    const char *own = SDL_getenv("LOM_ENHANCED");
    SDL_setenv_unsafe("LOM_NET_OWN", own ? ("=" + std::string(own)).c_str() : "-", 1);
    set_env(borrowed().c_str());
    following = false;
}

void take_inherited()
{
    const char *own = SDL_getenv("LOM_NET_OWN");
    if (!own)
        return;
    const std::string before = own;
    const char *given = SDL_getenv("LOM_ENHANCED");
    carried() = given ? given : "";
    restarted = !carried().empty();
    if (restarted)
        borrow(carried());
    set_env(before[0] == '=' ? before.c_str() + 1 : nullptr);
    SDL_unsetenv_unsafe("LOM_NET_OWN");
}

void resume_following()
{
    if (!carried().empty())
        borrow(carried());
    carried().clear();
}

std::string Difference::text() const
{
    std::string out;
    for (const auto &line : lines)
        out += (out.empty() ? "" : " ") + line;
    return out;
}

/** A release number as something to compare, or zero for text that is not one. */
static uint64_t release(const std::string &v)
{
    unsigned a, b, c, test = 0xffffff;
    int used = 0;
    if (std::sscanf(v.c_str(), "%u.%u.%u%n-test%u%n", &a, &b, &c, &used, &test, &used) < 3 || size_t(used) != v.size())
        return 0;
    return uint64_t(a & 0xffff) << 48 | uint64_t(b & 0xffff) << 32 | uint64_t(c & 0xff) << 24 | (test & 0xffffff);
}

static void version_difference(const Setup &setup, const uint8_t *p, size_t size, Difference &d)
{
    std::string theirs = size >= 12 + VERSION_FIELD ? plain(p + 12) : "";
    uint64_t mine = release(setup.version), other = release(theirs);
    if (!other || !mine || mine == other) {
        d.lines = { "Your friend has a different version of openlom. You both need the same one." };
        d.can_update = true;
    } else if (other > mine) {
        d.lines = { "Your friend has a newer openlom (" + theirs + "). Get it at lordsofmagic.net." };
        d.can_update = true;
    } else {
        d.lines = { "Ask your friend to update openlom to " + std::string(setup.version) + "." };
    }
}

#if __has_include("lom_enhanced.h")
static std::string titles(const std::vector<lom_fix_id> &ids)
{
    std::string out;
    size_t n = 0;
    for (lom_fix_id id : ids)
        if (n++ < 2)
            out += (n > 1 ? ", " : "") + std::string(lom_fix_describe(id)->title);
    if (n > 2)
        out += " and " + std::to_string(n - 2) + " more";
    return out;
}
#endif

#if __has_include("lom_enhanced.h")
/** The switches that, under the host's rules, would have a script that is only added when the game starts. */
static uint32_t waiting_under(uint8_t mode, uint32_t fixes)
{
    const bool was = following;
    const std::string held = borrowed();
    uint32_t waiting = 0;
    follow_host(mode, fixes);
    for (lom_fix_id id : LOM_NET_MATCHED)
        if ((fixes >> id & 1) && lom_fix_waits(id))
            waiting |= 1u << id;
    if (was)
        borrow(held);
    else
        stop_following();
    return waiting;
}
#endif

static void needs_restart(Difference &d)
{
    d.lines.push_back("openlom restarts and comes back to this game.");
    d.can_follow = false;
    d.can_restart = true;
}

static void rules_difference(const Setup &setup, const uint8_t *p, bool hosting, Difference &d)
{
    d.mode = p[44];
    d.fixes = get32(p + 45);
    if (d.mode != setup.mode) {
        std::string yours = setup.mode ? "Enhanced" : "Classic", theirs = d.mode ? "Enhanced" : "Classic";
        d.lines.push_back("Your friend plays " + theirs + ". " +
                          (hosting ? "Waiting for them to match your settings." : "You play " + yours + "."));
        d.can_follow = !hosting;
#if __has_include("lom_enhanced.h")
        if (!hosting && d.mode && waiting_under(d.mode, d.fixes))
            needs_restart(d);
#endif
        return;
    }
    uint32_t differ = d.fixes ^ setup.fixes;
    if (!differ)
        return;
    if (hosting) {
        d.lines.push_back("Your friend's fixes differ. Waiting for them to match.");
        return;
    }
#if __has_include("lom_enhanced.h")
    std::vector<lom_fix_id> on, off;
    uint32_t waiting = waiting_under(d.mode, d.fixes);
    bool waits = false;
    for (lom_fix_id id : LOM_NET_MATCHED)
        if (differ >> id & 1) {
            (d.fixes >> id & 1 ? on : off).push_back(id);
            waits |= (waiting >> id & 1) != 0;
        }
    if (!on.empty())
        d.lines.push_back("For this match, turn ON " + titles(on) + ".");
    if (!off.empty())
        d.lines.push_back("For this match, turn OFF " + titles(off) + ".");
    d.can_follow = !on.empty() || !off.empty();
    if (waits)
        needs_restart(d);
#endif
    if (d.lines.empty())
        d.lines.push_back("Your Fixes switches are not the same.");
}

static Shelved shelved(const std::string &id)
{
    return lom_net_shelf && !id.empty() ? lom_net_shelf(id) : Shelved();
}

static const ModSeen *among(const std::vector<ModSeen> &list, const std::string &id)
{
    for (const auto &m : list)
        if (m.id == id && !id.empty())
            return &m;
    return nullptr;
}

/** A release is older when one of its numbers is smaller at the first place two of them differ. */
static bool older(const std::string &a, const std::string &b)
{
    const char *x = a.c_str(), *y = b.c_str();
    while (*x || *y) {
        unsigned long n = 0, m = 0;
        for (; *x && *x != '.'; x++)
            n = n * 10 + unsigned(*x - '0');
        for (; *y && *y != '.'; y++)
            m = m * 10 + unsigned(*y - '0');
        if (n != m)
            return n < m;
        x += *x == '.';
        y += *y == '.';
    }
    return false;
}

struct Theirs {
    std::string files;
    std::vector<ModSeen> listed;
};

static Theirs their_mods(const uint8_t *p)
{
    Theirs t;
    t.files = p[126] == '-' && !p[127] ? "-" : ident(p + 126);
    for (int i = 0; i < p[125]; i++) {
        const uint8_t *e = p + HELLO_BASE + i * MOD_ENTRY;
        ModSeen m = {};
        m.id = ident(e);
        m.version = digits(reinterpret_cast<const char *>(e + MOD_ID), MOD_VERSION);
        std::memcpy(m.hash, e + MOD_ID + MOD_VERSION, MOD_HASH);
        if (!among(t.listed, m.id))
            t.listed.push_back(m);
    }
    return t;
}

/** Fills the lines and the one action for a difference in mods, and says whether a restart could settle it. */
static bool mods_difference(const Setup &setup, const Theirs &t, bool hosting, Difference &d, int &count)
{
    bool solvable = true;
    const auto named = [](const std::string &id) { return shelved(id).name; };
    const auto say = [&](const std::string &line) {
        d.lines.push_back(line);
        count++;
    };
    const auto want = [&](const std::string &id, const std::string &name, bool update) {
        if (d.can_get)
            return;
        d.can_get = true;
        d.updates = update;
        d.get = id;
        d.get_name = name;
    };

    /* A mod that is part of one game folder cannot be switched; original files take it out. */
    const std::string &mine_files = setup.files, &their_files = t.files;
    bool folder = false;
    if (mine_files != their_files && !mine_files.empty() && mine_files != "-") {
        std::string name = named(mine_files).empty() ? "a mod" : named(mine_files);
        if (hosting)
            say("Your game folder contains " + name + "; your friend's does not.");
        else
            say("Your game folder already contains " + name + ". Your friend " +
                (among(t.listed, mine_files) ? "added it in openlom instead." : "plays without it."));
        d.originals = true;
        folder = true;
    }
    if (mine_files != their_files && !their_files.empty() && their_files != "-") {
        std::string name = named(their_files).empty() ? "a mod" : named(their_files);
        if (hosting)
            say("Your friend's game folder does not have " + name + " the way yours does.");
        else
            say("Your friend's game folder contains " + name + ". Ask them to use original files and add " + name +
                " from Get mods.");
        solvable = false;
    }

    int unknown = 0, lacking = 0, extra = 0;
    for (const auto &theirs : t.listed) {
        const Shelved s = shelved(theirs.id);
        const ModSeen *mine = among(setup.listed, theirs.id);
        const std::string name = s.name.empty() ? std::string() : s.name;
        if (mine && !std::memcmp(mine->hash, theirs.hash, MOD_HASH))
            continue;
        if (folder && (theirs.id == mine_files))
            continue;
        if (hosting) {
            if (mine)
                say("Your friend has a different version of " + name + ".");
            else
                extra++;
            continue;
        }
        if (theirs.id.empty()) {
            unknown++;
            continue;
        }
        const std::string have = !s.installed.empty() || !mine ? s.installed : mine->version;
        if (!mine && !s.installed.empty() && (theirs.version.empty() || s.installed == theirs.version)) {
            say("Your friend uses " + name + ". It is off on this computer.");
        } else if (mine && mine->version != have && have == theirs.version) {
            say("Your " + name + " is updated once openlom restarts.");
        } else if (have.empty()) {
            if (!s.listed.empty()) {
                say("Your friend uses " + name + ".");
                want(theirs.id, name, false);
            } else if (s.looked) {
                unknown++;
            } else {
                lacking++;
                d.can_look = true;
            }
            solvable = false;
        } else if (have == theirs.version) {
            say("Your copy of " + name + " is not the same as your friend's.");
            solvable = false;
        } else if (older(have, theirs.version) && s.listed == theirs.version) {
            say("Your friend has a newer " + name + ".");
            want(theirs.id, name, true);
            solvable = false;
        } else if (older(have, theirs.version) && !s.looked) {
            say("Your friend has a newer " + name + ".");
            d.can_look = true;
            solvable = false;
        } else {
            say("Your friend has a different version of " + name + "." +
                (theirs.version.empty() ? std::string() : " One of you needs version " + theirs.version + "."));
            solvable = false;
        }
    }
    if (extra)
        say(extra > 1 ? "Your friend has extra mods and can turn them off." : "Your friend has an extra mod and can turn it off.");
    if (lacking) {
        say(lacking > 1 ? "Your friend uses " + std::to_string(lacking) + " mods you do not have."
                        : "Your friend uses a mod you do not have.");
    }
    if (unknown) {
        say("Your friend uses a mod that Get mods does not have. Ask them for it, or ask them to turn it off.");
        solvable = false;
    }
    for (const auto &mine : setup.listed)
        if (!among(t.listed, mine.id) && !(their_files == mine.id && !mine.id.empty())) {
            const std::string name = named(mine.id);
            say(hosting ? "Your friend does not have " + name + ". Turn it off, or send it to them."
                        : "Your friend does not use " + name + ".");
        }
    if (!count && setup.listed.size() == t.listed.size()) {
        say(hosting ? "Your friend's mod order differs." : "Same mods, different order.");
    }
    bool same = setup.listed.size() == t.listed.size();
    for (size_t i = 0; same && i < t.listed.size(); i++)
        same = !std::memcmp(t.listed[i].hash, setup.listed[i].hash, MOD_HASH);
    if (!hosting && solvable && !same) {
        d.set_mods = true;
        for (size_t i = t.listed.size(); i-- > 0;)
            d.load.push_back(t.listed[i].id);
    }
    return solvable;
}

static std::string counted(int n, const char *one, const char *many)
{
    return std::to_string(n) + " " + (n > 1 ? many : one);
}

Difference difference(const Setup &setup, uint64_t match_id, const uint8_t *p, size_t size, bool hosting)
{
    Difference d;
    uint16_t protocol = size >= 12 ? p[10] | p[11] << 8 : 0;
    if (protocol != PROTOCOL || size < HELLO_BASE || std::memcmp(p + 12, setup.version, VERSION_FIELD) ||
        p[125] > MODS_SENT || size != HELLO_BASE + size_t(p[125]) * MOD_ENTRY + AUTH) {
        version_difference(setup, p, size, d);
        return d;
    }
    uint64_t their_match = get64(p + 113);
    if (their_match && match_id && their_match != match_id) {
        d.lines = { "This code is for another match." };
        return d;
    }
    rules_difference(setup, p, hosting, d);
    const bool rules = !d.lines.empty();
    bool restart = d.can_restart;
    if (restart)
        d.lines.pop_back();
    const size_t ruled = d.lines.size();

    const Theirs t = their_mods(p);
    int mods = 0;
    bool files = false, solvable = true;
    if (std::memcmp(p + 49, setup.mods, MOD_HEX) || t.files != setup.files)
        solvable = mods_difference(setup, t, hosting, d, mods);
    if (d.lines.size() == ruled && !mods && get64(p + 36) != setup.data) {
        files = true;
        solvable = false;
        d.lines.push_back(setup.files == "-" ? "Your game files differ from your friend's and openlom does not know the change."
                          : t.files == "-"   ? "Your friend's game files are changed in a way openlom does not know."
                                             : "Your game files are not the same as your friend's.");
    }
    if (!hosting && (d.set_mods || d.originals)) {
        restart = true;
        d.can_follow = false;
    }
    if (!solvable || d.can_get || d.can_look)
        restart = d.can_follow = false;
    d.can_restart = restart;
    if (restart)
        d.lines.push_back("openlom restarts and comes back to this game.");

    std::string sum;
    if (rules)
        sum = d.mode != setup.mode ? std::string(d.mode ? "Enhanced mode" : "Classic mode")
                                   : counted(int(__builtin_popcount(d.fixes ^ setup.fixes)), "fix", "fixes");
    if (mods)
        sum += (sum.empty() ? "" : ", ") + counted(mods, "mod", "mods");
    if (files)
        sum += std::string(sum.empty() ? "" : ", ") + "game files";
    d.summary = "Differences: " + sum + ".";
    return d;
}

std::vector<uint8_t> hello_bytes(const Setup &setup, const Hello &h)
{
    std::vector<uint8_t> m;
    put32(m, h.term);
    put32(m, h.epoch);
    m.push_back(h.flags);
    m.push_back(h.ask);
    m.push_back(PROTOCOL);
    m.push_back(PROTOCOL >> 8);
    m.insert(m.end(), setup.version, setup.version + VERSION_FIELD);
    put64(m, setup.data);
    m.push_back(setup.mode);
    put32(m, setup.fixes);
    m.insert(m.end(), setup.mods, setup.mods + MOD_HEX);
    put64(m, h.match_id);
    m.push_back(h.faith);
    m.push_back(h.cls_level);
    m.push_back(h.lobby);
    m.push_back(h.seat);
    m.push_back(uint8_t(setup.listed.size()));
    const auto field = [&](const std::string &v, size_t n) {
        std::string out = v.substr(0, n);
        out.resize(n, '\0');
        m.insert(m.end(), out.begin(), out.end());
    };
    field(setup.files, MOD_ID);
    for (const auto &entry : setup.listed) {
        field(entry.id, MOD_ID);
        field(entry.version, MOD_VERSION);
        m.insert(m.end(), entry.hash, entry.hash + MOD_HASH);
    }
    m.insert(m.end(), h.nonce, h.nonce + KEY);
    m.insert(m.end(), h.heard, h.heard + KEY);
    m.insert(m.end(), h.proof, h.proof + MAC);
    m.push_back(h.give);
    m.insert(m.end(), h.key, h.key + KEY);
    return m;
}

Hello read_hello(const uint8_t *p, size_t size)
{
    Hello h = {};
    h.term = get32(p);
    h.epoch = get32(p + 4);
    h.flags = p[8];
    h.ask = p[9];
    h.match_id = get64(p + 113);
    h.faith = p[121];
    h.cls_level = p[122];
    h.lobby = p[123];
    h.seat = p[124];
    const uint8_t *a = p + size - AUTH;
    std::memcpy(h.nonce, a, KEY);
    std::memcpy(h.heard, a + KEY, KEY);
    std::memcpy(h.proof, a + 2 * KEY, MAC);
    h.give = a[2 * KEY + MAC];
    std::memcpy(h.key, a + 2 * KEY + MAC + 1, KEY);
    return h;
}
