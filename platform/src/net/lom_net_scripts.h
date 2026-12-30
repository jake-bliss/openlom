#pragma once
#include <cstdint>
#include <string>
#include <vector>

/* What the session has the game's own script interpreter do. */
struct Forces {
    int parties, units, cities;
};

struct ScriptSlot { unsigned tag; union { int i; float f; void *p; }; };
extern ScriptSlot lom_autocalc_should_proc;
void lom_e_run(void *vm, const char *path) __asm__("__ZN4G9Lx15script_run_fileEPKc");
extern "C" void *game_script_vm;

/**
 * Runs script text built only from constants and local numbers; nothing received is ever passed here.
 */
void run_script(const std::string &text);
void show_notices();
void message_box(const std::string &text, bool lasting = false, const char *once = nullptr);
/** Reads a number the script leaves behind through the one global it can be popped into; the rule is set again after. */
int script_count(const std::string &text);
/** The leader cannot be looked up while a battle holds the parties. */
bool in_battle();
Forces count_forces(int player);
/** Fights between people, and computer attacks on a guest, are always calculated; the rest stay as they were. */
/** Unit ids of the player that carry a brain the computer's turn scripts could have given. */
std::vector<int> brained_units(int player);
/** The same brains counted from the game's own brain list, which does not depend on finding the armies first. */
int listed_brains(int player);
void hand_back_side(int player, const std::vector<int> &keep);
void set_battle_rule();
/** No screen exists for two people at two machines, and the game would let one of them answer for the other. */
/** Nobody may answer for a remote person: a trade with them is called off, and a computer's approach is noted to tell them. */
void set_barter_rule();
/** Whether a computer's approach to the other person was called off since this was last asked. */
uint32_t take_offers();
