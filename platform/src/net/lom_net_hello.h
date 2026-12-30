#pragma once
#include "lom_net_wire.h"
extern "C" {
#include "lom_mods.h"
}

#include <string>
#include <vector>

/* A greeting is HELLO_BASE bytes, one MOD_ENTRY for each mod, then AUTH bytes of proof. */
enum { MOD_HEX = 64, MOD_ID = 64, MOD_VERSION = 32, MOD_HASH = 32, MOD_ENTRY = MOD_ID + MOD_VERSION + MOD_HASH, MODS_SENT = 64 };
enum { HELLO_BASE = 126 + MOD_ID, AUTH = 2 * KEY + MAC + 1 + KEY };

struct ModSeen {
    std::string id, version;
    uint8_t hash[MOD_HASH];
};

/** What this computer holds under a mod's id: the only source of any name shown. */
struct Shelved {
    std::string name, installed, listed;
    /* The Get mods list has been read this run. */
    bool looked = false;
};
extern Shelved (*lom_net_shelf)(const std::string &id);

struct Setup {
    char version[VERSION_FIELD];
    uint64_t data;
    uint8_t mode;
    uint32_t fixes;
    char mods[MOD_HEX];
    /* The game folder's own files: "" original, a known mod's id, or "-". */
    std::string files;
    std::vector<ModSeen> listed;
};

/** A greeting's fields apart from the setup, which difference() compares where they lie. */
struct Hello {
    uint32_t term, epoch;
    uint8_t flags, ask;
    uint64_t match_id;
    uint8_t faith, cls_level, lobby, seat;
    /* The sender's number for this connection, the one it heard from us, and its proof over both. */
    uint8_t nonce[KEY], heard[KEY], proof[MAC], give, key[KEY];
};

std::vector<uint8_t> hello_bytes(const Setup &setup, const Hello &h);
/** Only for a greeting that difference() passed. */
Hello read_hello(const uint8_t *p, size_t size);
/** True when the rules this machine plays by have changed. */
bool take_rules(Setup &setup);
void take_setup(Setup &setup);
/** Received text reaches the screen only through this, so it can never end the script string it is put in. */
std::string plain(const uint8_t *p);
/** What the other game does differently, worded for this side; no lines when the two can play each other. */
struct Difference {
    std::vector<std::string> lines;
    bool can_follow = false, can_update = false, can_restart = false;
    /* One line that stands for all of them when they do not fit. */
    std::string summary;
    /* What one click can do about the mods: read the Get mods list, get or update `get`, or use original files. */
    bool can_look = false, can_get = false, updates = false, originals = false;
    std::string get, get_name;
    /* Set when the restart has to run another list of mods, highest first, as the list file has them. */
    bool set_mods = false;
    std::vector<std::string> load;
    uint8_t mode = 0;
    uint32_t fixes = 0;
    std::string text() const;
};

Difference difference(const Setup &setup, uint64_t match_id, const uint8_t *p, size_t size, bool hosting);
/** Plays by the host's mode and switches until stop_following; nothing is saved. */
void follow_host(uint8_t mode, uint32_t fixes);
/** True when this process started under the host's rules, so what was built at its start still shows them. */
bool stop_following();
/** Follows the host into the next start of this process. */
void follow_into_restart(uint8_t mode, uint32_t fixes);
/** For the start of the process: reads what follow_into_restart passed on and takes it out of the environment. */
void take_inherited();
/** Goes on following once the screens of the restarted game have left any earlier session. */
void resume_following();
