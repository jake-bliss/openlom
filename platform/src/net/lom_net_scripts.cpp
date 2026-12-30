#include "lom_net_scripts.h"
#include "lom_net_session.h"
#include "lom_net_wire.h"
#include "lom_platform.h"

#include <algorithm>

void run_script(const std::string &text)
{
    lom_files_confine_match(session.work.c_str(), session.service != nullptr);
    std::string path = session.work + "/netplay.gs";
    if (write_file(path, reinterpret_cast<const uint8_t *>(text.data()), text.size()))
        lom_e_run(game_script_vm, path.c_str());
}

static void open_box(const std::string &text)
{
    run_script("storydict begin \"" + text + "\" open_messagebox_dialog end\n");
}

void message_box(const std::string &text, bool lasting, const char *once)
{
    SAY("notice: %s", text.c_str());
    if (!session.ready) {
        open_box(text);
        return;
    }
    /* The other computer can cause notices, so each shows once a turn and only the unimportant ones make room. */
    if (session.noticed_epoch != session.epoch) {
        session.noticed_epoch = session.epoch;
        session.noticed.clear();
    }
    auto listed = [](const std::vector<std::string> &all, const std::string &t) { return std::find(all.begin(), all.end(), t) != all.end(); };
    std::string key = once ? once : text;
    if (listed(session.noticed, key) || std::find(session.notices.begin(), session.notices.end(), text) != session.notices.end())
        return;
    session.noticed.push_back(key);
    if (lasting)
        session.lasting.push_back(text);
    if (session.notices.size() >= 4) {
        auto spare = std::find_if(session.notices.begin() + 1, session.notices.end(),
                                  [&](const std::string &n) { return !listed(session.lasting, n); });
        if (spare != session.notices.end())
            session.notices.erase(spare);
        else if (!lasting)
            return;
    }
    session.notices.push_back(text);
}

/**
 * The game drops a box asked for while another story window is up, and its own story windows replace ours, so a
 * notice in a match stays queued until our text has been on screen and the window has closed.
 */
void show_notices()
{
    if (session.notices.empty() || !session.ready || session.fighting)
        return;
    double now = now_ms();
    if (now - session.notice_checked < 250)
        return;
    session.notice_checked = now;
    if (in_battle())
        return;
    /* 0 no story window, 1 somebody else's, 2 the front notice. */
    int window = script_count("storydict begin story_dlg dialogisopen?{story_dialog_text \"" + session.notices.front() +
                              "\" strcmp 0 eq{2}{1}ifelse}{0}ifelse end");
    set_battle_rule();
    if (window == 0 && session.notice_up) {
        session.notice_up = false;
        session.notices.pop_front();
    } else if (window == 1) {
        session.notice_up = false;
    }
    if (window == 0 && !session.notices.empty()) {
        SAY("showing notice: %s", session.notices.front().c_str());
        open_box(session.notices.front());
        session.notice_up = true;
    }
}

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

bool in_battle()
{
    bool fighting = script_count("incombat{1}{0}ifelse") != 0;
    set_battle_rule();
    return fighting;
}

Forces count_forces(int player)
{
    std::string p = std::to_string(player);
    Forces f = { script_count("0 " + p + " {ARMY_NUM_UNITS getarmydata 0 gt{1 add}if} enumallplayerarmies"),
             script_count("0 " + p + " {{pop 1 add} enumunits} enumallplayerarmies"),
             script_count("0 " + p + " {pop 1 add} enumplayercities") };
    set_battle_rule();
    set_barter_rule();
    return f;
}

namespace {

/* Every brain the computer's turn scripts attach; the guards' security brains are not among them. */
#define TURN_BRAINS "/primary_brain /secondary_brain /explore_brain /spy_brain /antispy_brain /pirate_brain " \
    "/dpw_brain /research_brain /barter_brain /train_brain /fleet_brain /transport_brain " \
    "/engage_special_building_brain /special_building_brain /cr5_brain"

/** Runs body for every unit of the player that has one of those brains, with its unit id in brained_id. */
std::string each_brained_unit(int player, const std::string &body)
{
    return std::to_string(player) + " {/brained_army exch def brained_army {brained_army exch UNIT_UNIQUE_ID getunitdata "
           "/brained_id exch def brained_id -1 ne{brained_id championhasbrain?{mine brained_id getchampionbrainname known{" + body +
           "}if}if}if}enumunits} enumallplayerarmies";
}

const std::string mine_dict = "8 dict begin /mine 20 dict def [" TURN_BRAINS "]{mine exch 1 put}forall ";

}

std::vector<int> brained_units(int player)
{
    std::vector<int> ids;
    int count = script_count(mine_dict + "0 " + each_brained_unit(player, "1 add") + " end");
    for (int k = 0; k < count; k++)
        ids.push_back(script_count(mine_dict + "-1 " + std::to_string(k) + " " +
                                   each_brained_unit(player, "dup 0 eq{exch pop brained_id exch}if 1 sub") + " pop end"));
    return ids;
}

int listed_brains(int player)
{
    return script_count("0 [" TURN_BRAINS "]{{pop pop dup -1 eq{pop}{ARMY_OWNER getarmydata " + std::to_string(player) +
                        " eq{1 add}if}ifelse}enummatchingchampionbrains}forall");
}

/* The computer's brains order their armies again at every turn start, so they go before the orders do. */
void hand_back_side(int player, const std::vector<int> &keep)
{
    std::string ids;
    for (int id : keep)
        ids += " " + std::to_string(id);
    std::string p = std::to_string(player);
    std::string removal = each_brained_unit(player, "true [" + ids + "]{brained_id ne and}forall{brained_id removechampionbrain}if");
    std::string orders = p + " 0 setplayeraistatus 0 " + p + " {stoparmy} enumallplayerarmies pop\n";
    run_script(mine_dict + "\n" + removal + " end\n" + orders);
    set_battle_rule();
    set_barter_rule();
}

void set_battle_rule()
{
    run_script("{2 copy anythingowner getplayeraistatus 0 eq exch anythingowner getplayeraistatus 0 eq eq "
                   "3 1 roll anythingowner dup getplayeraistatus 0 eq exch " +
                   std::to_string(session.hosting ? session.seat : 1 - session.seat) + " ne and exch pop or}setautocalcshouldbeusedproc\n");
}

void set_barter_rule()
{
    std::string me = std::to_string(session.seat);
    std::string away = "dup getplayeraistatus 0 eq exch " + me + " ne and";
    run_script("userdict /lombarterproc known not{userdict /lombarterproc getbarterproc put}if "
               "{getbarterplayers " + away + " exch " + away + " or"
               "{getbarterstate 0 eq{getbarterplayers " + me + " eq exch " + me + " eq or"
               "{storydict begin \"Trading between two people is not available online yet.\" open_messagebox_dialog end}"
               "{userdict /lomoffers 1 put}ifelse getbarterplayers pop playercancelbartersession}"
               "{getbarterstate 1 eq{userdict /lomoffers 1 put " + std::to_string(1 - session.seat) + " playerbarternotinterested}if}ifelse}"
               "{userdict /lombarterproc get exec}ifelse}setbarterproc\n");
}

uint32_t take_offers()
{
    bool any = script_count("userdict /lomoffers known{userdict /lomoffers get}{0}ifelse") == 1;
    run_script("userdict /lomoffers 0 put\n");
    set_battle_rule();
    return any;
}
