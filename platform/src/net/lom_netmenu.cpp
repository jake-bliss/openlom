#include "lom_net_hello.h"
#include "lom_net_transport.h"
#include "lom_netplay.h"
#include "lom_netcode.h"
extern "C" {
#include "../mods/mods.h"
#include "../mods/mods_screen_internal.h"
#include "../mods/mods_known.h"
#include "../mods/mods_shop.h"
#include "lom_mods.h"
}

#include <SDL3/SDL.h>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <random>
#include <string>
#include <vector>

/* The Multiplay screens: one dialog in the game's own frames, whose words and buttons are written from here. */
namespace {
const char DEFS[] =
    "\r\ntrue[/standard_font_15 /JUST_CENTER /EDITBOX_SCROLL /dialog /getdialogdict /dialoginfo /button /additem\r\n"
    "/opendialog /closeifopen /closedialog /free_object /stonepanel /doodad /setdialogbackground /dialogposition\r\n"
    "/editbox /setmaxitems /seteditboxtext /refreshdialog /kill /newdlg]{knownanywhere? and}forall\r\n"
    "{userdict /openlom_net 80 dict put\r\n"
    "openlom_net begin\r\n"
    "/medium_bf knownanywhere?{/on_bf medium_bf def}{/on_bf 100 25 stonebuttonframe def}ifelse\r\n"
    "/on_wbf 210 25 stonebuttonframe def\r\n"
    "/on_dlg 0 def /on_page 0 def /on_small 0 def /on_title\"\"def /on_text[]def /on_btn[]def /on_wide[]def\r\n"
    "/on_tn[/on_t0 /on_t1 /on_t2 /on_t3 /on_t4 /on_t5 /on_t6 /on_t7 /on_t8]def /on_names[/on_b0 /on_b1 /on_b2 /on_b3]def /on_nr 0 def /on_nb 0 def\r\n"
    "/on_line{EDITBOX_SCROLL 408 20\"\"0 standard_font_15 JUST_CENTER editbox}def\r\n"
    "/on_click{openlom_net begin \"openlom/net-l\"exch on_cat fileexists pop end}def\r\n"
    "/on_draw{openlom_net begin on_tbox on_title seteditboxtext\r\n"
    "0 1 on_nr 1 sub{/on_i exch def on_tn on_i get load on_text on_i get seteditboxtext}for on_dlg refreshdialog end}def\r\n"
    "/on_row{/on_i exch def on_tn on_i get on_line def}def\r\n"
    "/on_button{/on_i exch def on_names on_i get on_wide on_i get 1 eq{on_wbf}{on_bf}ifelse\r\n"
    "on_btn on_i get standard_font_15 button def}def\r\n"
    "/on_show{openlom_net begin\r\n"
    "/on_h on_small 2 eq{480}{on_small 1 eq{150}{390}ifelse}ifelse def /on_w on_small 0 eq{440}{640}ifelse def\r\n"
    "/on_dx on_small 0 eq{0}{100}ifelse def /on_dy on_small 2 eq{150}{0}ifelse def\r\n"
    "/on_pg on_w on_h stonepanel def /on_bk on_pg 0 0 on_w on_h doodad def\r\n"
    "on_dlg on_bk setdialogbackground on_dlg on_small 2 eq{0 0}{on_small 1 eq{0 330}{100 44}ifelse}ifelse dialogposition\r\n"
    "on_dlg 20 setmaxitems\r\n"
    "/on_tbox on_line def on_dlg on_tbox 16 on_dx add 10 on_dy add{}{}{}additem pop\r\n"
    "/on_nr on_text length def /on_nb on_btn length def\r\n"
    "0 1 on_nr 1 sub{on_row}for\r\n"
    "on_nr 0 gt{on_dlg on_t0 16 on_dx add 40 on_dy add{}{openlom_net /on_dlg get pop \"openlom/net-l0.gs\"fileexists pop}{}additem pop}if\r\n"
    "on_nr 1 gt{on_dlg on_t1 16 on_dx add 68{}{\"openlom/net-l1.gs\"fileexists pop}{}additem pop}if\r\n"
    "on_nr 2 gt{on_dlg on_t2 16 on_dx add 96{}{\"openlom/net-l2.gs\"fileexists pop}{}additem pop}if\r\n"
    "on_nr 3 gt{on_dlg on_t3 16 on_dx add 124{}{\"openlom/net-l3.gs\"fileexists pop}{}additem pop}if\r\n"
    "on_nr 4 gt{on_dlg on_t4 16 on_dx add 152{}{\"openlom/net-l4.gs\"fileexists pop}{}additem pop}if\r\n"
    "on_nr 5 gt{on_dlg on_t5 16 on_dx add 180{}{\"openlom/net-l5.gs\"fileexists pop}{}additem pop}if\r\n"
    "on_nr 6 gt{on_dlg on_t6 16 on_dx add 208{}{\"openlom/net-l6.gs\"fileexists pop}{}additem pop}if\r\n"
    "on_nr 7 gt{on_dlg on_t7 16 on_dx add 236{}{\"openlom/net-l7.gs\"fileexists pop}{}additem pop}if\r\n"
    "on_nr 8 gt{on_dlg on_t8 16 on_dx add 264{}{\"openlom/net-l8.gs\"fileexists pop}{}additem pop}if\r\n"
    "0 1 on_nb 1 sub{on_button}for\r\n"
    "/on_y0 on_small 0 eq{308}{96}ifelse on_dy add def\r\n"
    "/on_x0 on_nb 1 eq{170}{66}ifelse on_dx add def\r\n"
    "on_nb 0 gt{on_dlg on_b0 on_x0 on_y0{}{\"openlom/net-b0.gs\"fileexists pop}{}additem pop}if\r\n"
    "on_nb 1 gt{on_dlg on_b1 270 on_dx add on_wide 0 get 1 eq{24 add}if on_y0{}{\"openlom/net-b1.gs\"fileexists pop}{}additem pop}if\r\n"
    "on_nb 2 gt{on_dlg on_b2 on_nb 3 eq{170}{66}ifelse on_y0 40 add{}{\"openlom/net-b2.gs\"fileexists pop}{}additem pop}if\r\n"
    "on_nb 3 gt{on_dlg on_b3 270 on_y0 40 add{}{\"openlom/net-b3.gs\"fileexists pop}{}additem pop}if\r\n"
    "on_draw\r\n"
    "end}def\r\n"
    "/on_hide{openlom_net begin\r\n"
    "0 1 on_nr 1 sub{on_tn exch get free_object}for\r\n"
    "\r\n"
    "0 1 on_nb 1 sub{on_names exch get free_object}for\r\n"
    "/on_tbox free_object /on_bk free_object /on_pg free_object /on_nr 0 def /on_nb 0 def\r\n"
    "end}def\r\n"
    "/on_new{/on_dlg 4 dialog def\r\n"
    "on_dlg -1 0 0{openlom_net /on_show get exec}{openlom_net /on_hide get exec}{\"openlom/net-esc.gs\"fileexists pop}dup dialoginfo}def\r\n"
    "/on_drop{on_dlg type /integertype eq on_dlg 0 eq and not{on_dlg closeifopen /on_dlg free_object /on_dlg 0 def}if}def\r\n"
    "end}if\r\n";

/* Appended to the main menu; the dictionary is defined again if a new game has cleared it. */
const char HOOK[] =
    "userdict /openlom_net known{userdict /openlom_net get begin\r\n"
    "true[/newdlg /getdialogdict]{knownanywhere? and}forall{newdlg type /integertype eq{newdlg getdialogdict type /dicttype eq{\r\n"
    "newdlg getdialogdict /newgame_additems known{\r\n"
    "/on_menu newdlg getdialogdict def /on_menu_items on_menu /newgame_additems get def\r\n"
    "/on_items{openlom_net /on_menu_items get exec\r\n"
    "userdict /selectserviceprovider{\"openlom/net-open.gs\"fileexists pop}put\r\n"
    "\"openlom/net-menu.gs\"fileexists pop}def\r\n"
    "on_menu /newgame_additems{openlom_net /on_items get exec}put\r\n"
    "}if}if}if}if\r\n"
    "end}if\r\n";

enum Page { CLOSED, MENU, HOST, JOIN, LOBBY, RESUME, CONFIRM, WAIT, HOST_ALONE, GUEST_ALONE };

const char *const FAITHS[] = { "Life", "Death", "Order", "Chaos", "Fire", "Water", "Earth", "Air" };
const char *const CLASSES[] = { "Warrior", "Wizard", "Thief" };
const char *const LEVELS[] = { "Easy", "Medium", "Hard" };

Page page = CLOSED;
lom_net_seat me = { 4, 0, false };
bool hide, typing, watching, panel;
std::string code, trouble;
Uint64 host_seen;
std::vector<lom_net_saved> saved;
size_t picked;
std::vector<std::string> actions;
Uint64 asked_at;
std::string shown_layout = "closed", shown_text;
std::vector<std::string> shown_buttons;

/* The Get mods work the lobby asked for, so that nothing uses the network without a click. */
enum Shop { IDLE, LOOKING, GETTING, FAILED } shop;
bool shop_cancel;
std::string shop_for, shop_name;
/* Which page of the full list of differences is shown; the short form is -1. */
int listing = -1;
/* The kept match this side is resuming, if any. */
std::string resuming_path;


struct Screen {
    std::string title;
    std::vector<std::string> lines, buttons;
    bool small, full;
};

std::string data_path() { return lom_netplay_dir() + "/.net.gs"; }

std::string screen_script_path() { return lom_netplay_dir() + "/.netsync.gs"; }

std::string new_code()
{
    std::random_device r;
    std::string out;
    static const char letters[] = "ABCDEFGHJKMNPQRSTWXYZ";
    for (int i = 0; i < 6; i++)
        out += letters[r() % (sizeof letters - 1)];
    return out;
}

std::string hide_line() { return std::string("Hide my address: ") + (hide ? "Yes" : "No") + "  (click to change)"; }
std::string faith_line() { return std::string("Your faith: ") + FAITHS[me.faith] + "  (click to change)"; }
std::string class_line() { return std::string("Your leader: ") + CLASSES[me.cls] + "  (click to change)"; }

std::string seat_words(const lom_net_seat &s)
{
    return std::string(FAITHS[s.faith & 7]) + " " + CLASSES[s.cls % 3] + (s.ready ? " - ready" : " - choosing");
}

std::string level_line(int level) { return std::string("Difficulty: ") + LEVELS[level % 3]; }

std::string shown_code(const std::string &code)
{
    char out[LOM_CODE_SHOWN];
    lom_code_shown(code.c_str(), out);
    return out;
}

std::string typed_code()
{
    return shown_code(code) + (code.size() == LOM_CODE_LETTERS / 2 ? " _" : "_");
}

void address_lines(std::vector<std::string> &lines)
{
    lines.push_back(hide ? "Your friend cannot see your internet" : "Your friend can see your internet");
    lines.push_back(hide ? "address. This can be slower." : "address. Hiding it can be slower.");
}

std::string saved_words(const lom_net_saved &s)
{
    char day[24] = "";
    time_t when = time_t(s.when);
    std::strftime(day, sizeof day, "%b %d", std::localtime(&when));
    return std::string(FAITHS[s.my_faith & 7]) + " against " + FAITHS[s.their_faith & 7] + ", day " +
           std::to_string(s.day) + ", " + day;
}

void wrap(std::vector<std::string> &lines, std::string text)
{
    while (text.size() > 40) {
        size_t cut = text.rfind(' ', 40);
        if (cut == std::string::npos)
            break;
        lines.push_back(text.substr(0, cut));
        text.erase(0, cut + 1);
    }
    lines.push_back(text);
}

Shelved shelf(const std::string &id)
{
    Shelved s;
    for (int i = 0; i < lom_mods_count; i++)
        if (id == lom_mods_rows[i].info.id)
            s.name = lom_mods_rows[i].info.name;
    const lom_shop *state = lom_shop_state();
    s.looked = state->list.count > 0;
    for (int i = 0; i < state->list.count; i++)
        if (id == state->list.mods[i].id) {
            s.listed = state->list.mods[i].version;
            if (s.name.empty())
                s.name = state->list.mods[i].name;
        }
    if (s.name.empty() && lom_known_name(id.c_str()))
        s.name = lom_known_name(id.c_str());
    if (lom_mods_dir[0]) {
        char have[32] = "";
        lom_list_installed(lom_mods_dir, id.c_str(), have, sizeof have);
        s.installed = have;
    }
    /* A name is drawn inside a script string, whoever wrote it. */
    for (char &c : s.name)
        if (c < ' ' || c >= 127 || std::strchr("\"\\()", c))
            c = '?';
    if (s.name.size() > 40)
        s.name = s.name.substr(0, 37) + "...";
    return s;
}

void shop_step()
{
    if (shop != LOOKING && shop != GETTING)
        return;
    const lom_shop *state = lom_shop_state();
    if (state->busy) {
        lom_shop_step(shop_cancel);
        shop_cancel = false;
        return;
    }
    bool done = state->list.count > 0;
    if (shop == GETTING) {
        const Shelved s = shelf(shop_for);
        done = !s.installed.empty() && s.installed == s.listed;
    }
    shop = done ? IDLE : FAILED;
    SDL_Log("net menu: get mods %s: %s %s", done ? "done" : "failed", state->told1, state->told2);
    if (done) {
        lom_mods_asked("do-refresh.gs");
        lom_netplay_recheck();
    }
}

void shop_look()
{
    if (!lom_mods_dir[0] || !lom_shop_offered()) {
        trouble = "Get mods is not available in this version of openlom.";
        return;
    }
    shop = LOOKING;
    shop_cancel = false;
    shop_name.clear();
    lom_shop_open(lom_mods_dir);
}

void shop_get(const std::string &id, const std::string &name)
{
    const lom_shop *state = lom_shop_state();
    for (int i = 0; i < state->list.count; i++)
        if (id == state->list.mods[i].id) {
            shop = GETTING;
            shop_for = id;
            shop_name = name;
            shop_cancel = false;
            lom_shop_install(i);
        }
}

/** Whether this run has mods or game files borrowed from the host. */
bool borrowed_run() { return lom_mods_overridden() || lom_known_borrowed(); }

/** What differs takes the place of the choices, which cannot matter until the games agree. */
void differences(const lom_net_view &v, Screen &s)
{
    std::vector<std::string> list;
    for (const auto &sentence : v.differs) {
        if (!list.empty())
            list.push_back("");
        wrap(list, sentence);
    }
    if (!v.hosting && (v.can_follow || v.can_restart)) {
        list.push_back("");
        wrap(list, "Your own settings come back after the match.");
    }
    if (!v.hosting && borrowed_run()) {
        list.push_back("");
        wrap(list, lom_mods_overridden() ? "Leaving restarts openlom with your own mods."
                                         : "Leaving restarts openlom with your own files.");
    }
    if (!v.hosting && v.can_get && v.updates) {
        list.push_back("");
        wrap(list, "This updates your copy of " + v.get_name + ". Games you saved with the old one may not load.");
    }
    if (!trouble.empty()) {
        list.push_back("");
        wrap(list, trouble);
    }
    const lom_shop *state = lom_shop_state();
    const bool busy = !v.hosting && (shop == LOOKING || shop == GETTING);
    if (!v.hosting && shop != IDLE) {
        list.clear();
        const bool failed = shop == FAILED;
        wrap(list, shop_name.empty() ? (failed ? "The Get mods list could not be read." : "Reading the Get mods list.")
                                     : (failed ? "Could not get " : "Getting ") + shop_name + ".");
        list.push_back("");
        wrap(list, failed && !std::strncmp(state->told1, "Cancelled", 9) ? "Cancelled." : state->told1);
        if (shop == FAILED)
            wrap(list, state->told2);
    }
    bool more = false;
    s.lines.resize(4);
    s.lines.push_back("");
    /* The longest lists give up first the player lines and then the gaps between sentences. */
    if (s.lines.size() + list.size() > 9)
        s.lines.clear();
    if (list.size() > 9)
        list.erase(std::remove(list.begin(), list.end(), std::string()), list.end());
    if (list.size() > 9) {
        more = true;
        if (listing < 0) {
            list.clear();
            wrap(list, v.summary);
            if (v.can_restart) {
                list.push_back("");
                wrap(list, "openlom restarts and comes back to this game.");
                wrap(list, "Your own settings come back after the match.");
            }
        } else {
            const size_t pages = (list.size() + 8) / 9, page_at = size_t(listing) % pages;
            list.erase(list.begin(), list.begin() + page_at * 9);
        }
    }
    s.lines.insert(s.lines.end(), list.begin(), list.end());
    s.lines.resize(9);
    s.buttons.clear();
    if (busy)
        s.buttons = { "Cancel" };
    else if (v.hosting)
        s.buttons = { v.originals ? "Use original files" : "Copy code" };
    else if (v.can_update)
        s.buttons = { "Get update" };
    else if (shop == FAILED)
        s.buttons = { "Try again" };
    else if (v.can_get)
        s.buttons = { v.updates ? "Update it" : "Get it" };
    else if (v.can_look)
        s.buttons = { "Look in Get mods" };
    else if (v.originals)
        s.buttons = { "Use original files" };
    else if (v.can_follow)
        s.buttons = { "Match host" };
    else if (v.can_restart)
        s.buttons = { "Match host and restart" };
    if (more && !busy)
        s.buttons.push_back(listing < 0 ? "Show all" : "More");
    s.buttons.push_back("Leave");
}

Screen build(const lom_net_view &v)
{
    Screen s = { "", {}, {}, false, false };
    const char *link = v.direct ? "Connected directly" : "Connected through the meeting service";
    switch (page) {
    case MENU:
        s.title = "Multiplay (early test)";
        s.lines = { "Play with a friend over the internet.", "You take turns, one at a time.", "",
                    "Play only with friends you trust:",
                    "your game loads what theirs sends,", "and cannot check all of it." };
        s.buttons = { "Host", "Join", "Back" };
        if (!lom_netplay_available()) {
            s.lines = { "Online play is not available", "in this version of openlom." };
            s.buttons = { "Back" };
        } else if (!saved.empty())
            s.buttons.push_back("Resume");
        if (!trouble.empty()) {
            s.lines.clear();
            wrap(s.lines, trouble);
            s.lines.resize(6);
        }
        break;
    case HOST:
        s.title = "Host a game";
        s.lines = { faith_line(), class_line(), level_line(me.level) + "  (click to change)", hide_line() };
        address_lines(s.lines);
        s.buttons = { "Get a code", "Back" };
        break;
    case JOIN:
        s.title = "Join a game";
        s.lines = { "Type or paste your friend's code.", "Code:  " + typed_code(), faith_line(), class_line(),
                    hide_line() };
        address_lines(s.lines);
        s.lines.push_back(trouble);
        s.buttons = { "Join", "Back" };
        break;
    case LOBBY: {
        s.title = v.hosting ? "Your game" : "Your friend's game";
        std::string other = !v.peer ? (v.hosting ? "waiting..." : "looking for the host...")
                                    : !v.differs.empty() ? "games differ"
                                    : !v.matched ? "cannot play with you" : seat_words(v.theirs);
        s.lines = { !v.hosting ? "Joining with the code:"
                    : v.resuming ? "Send your friend this new code:" : "Send your friend this code:", shown_code(v.code),
                    (v.hosting ? "You (host): " : "You: ") + seat_words(v.mine),
                    (v.hosting ? "Friend: " : "Host: ") + other };
        if (v.resuming) {
            s.lines.push_back(v.hosting ? "Resuming a match from day " + std::to_string(v.day)
                                        : std::string("Resuming a kept match."));
            s.lines.push_back("");
            s.lines.push_back("");
        } else {
            s.lines.push_back(faith_line());
            s.lines.push_back(class_line());
            s.lines.push_back(v.hosting ? level_line(me.level) + "  (click to change)"
                              : v.matched ? level_line(v.theirs.level) : std::string());
        }
        bool can = v.matched && !v.creating &&
                   (!v.hosting || (v.theirs.ready && (v.resuming || v.theirs.faith != v.mine.faith)));
        std::string note = trouble;
        if (v.cut)
            note = "Cannot reach the meeting service. It is down, busy, or you are offline.";
        else if (v.creating)
            note = "Making the world. This takes a moment...";
        else if (!v.refusal.empty())
            note = v.refusal;
        else if (note.empty() && v.matched && !can)
            note = !v.theirs.ready ? "Start waits until your friend is ready." : "Choose different faiths to start.";
        else if (note.empty() && v.peer && can)
            note = v.hosting ? link : v.mine.ready ? "Waiting for your friend to press Start."
                                                   : "Press Ready when you have chosen.";
        const bool nobody = note.empty() && !v.peer && !v.hosting && SDL_GetTicks() - host_seen > 8000;
        if (nobody)
            note = "Nobody is hosting that code. Ask your friend for the new one.";
        else if (note.empty() && !can)
            note = v.hosting ? "Start waits until your friend joins." : "Looking for your friend's game...";
        if (v.peer || v.hosting)
            host_seen = SDL_GetTicks();
        size_t cut = note.size() > 40 ? note.rfind(' ', 40) : std::string::npos;
        s.lines.push_back(note.substr(0, cut));
        s.lines.push_back(cut == std::string::npos ? "" : note.substr(cut + 1, 60));
        s.buttons = { "Leave" };
        if (v.hosting)
            s.buttons.insert(s.buttons.begin(), "Copy code");
        if (can)
            s.buttons = { v.hosting ? "Start" : v.mine.ready ? "Not ready" : "Ready", "Leave" };
        if (can && v.hosting)
            s.buttons.push_back("Copy code");
        /* A joiner who was refused stops talking, so the host keeps the list after giving up on hearing them. */
        if (!v.differs.empty() && (v.peer || v.hosting))
            differences(v, s);
        if (v.host_lost) {
            s.lines = { "" };
            wrap(s.lines, v.refusal);
            s.lines.resize(9);
            s.buttons = { "Leave" };
        }
        break;
    }
    case RESUME:
        s.title = "Resume a match";
        for (size_t i = 0; i < saved.size() && i < 6; i++)
            s.lines.push_back((i == picked ? "> " : "") + saved_words(saved[i]) + (i == picked ? " <" : ""));
        s.lines.resize(6);
        s.lines.push_back(hide_line());
        if (!trouble.empty()) {
            size_t cut = trouble.size() > 40 ? trouble.rfind(' ', 40) : std::string::npos;
            s.lines.push_back(trouble.substr(0, cut));
            s.lines.push_back(cut == std::string::npos ? "" : trouble.substr(cut + 1));
        }
        s.buttons = { "Resume", "Delete", "Back" };
        break;
    case CONFIRM:
        s.title = "Delete this match?";
        s.lines = { saved_words(saved[picked]), "", "It cannot be brought back." };
        s.buttons = { "Delete", "Keep" };
        break;
    case WAIT:
        s.title = v.their_battle ? std::string("Your friend is in a battle.")
                                 : "Your friend is playing. Day " + std::to_string(v.day) + ".";
        s.lines = { "Your turn comes when theirs ends.",
                    v.cut ? "Cannot reach the meeting service." : v.peer ? link : "Connecting..." };
        s.buttons = { "Leave game" };
        s.small = true;
        if (v.awaiting) {
            s.title = "Getting the game from your friend...";
            s.lines = { v.cut ? "Cannot reach the meeting service." : v.peer ? link : "Waiting to reach your friend..." };
            s.small = false;
            s.full = true;
        }
        break;
    case HOST_ALONE:
        s.title = "Waiting for your friend to come back...";
        s.lines = { "Your code is  " + shown_code(v.code) };
        if (v.cut)
            s.lines.push_back("Cannot reach the meeting service.");
        s.buttons = { "Let the computer play", "Leave game" };
        s.small = true;
        break;
    case GUEST_ALONE:
        s.title = "The host has gone. Waiting...";
        s.lines = { "Or take over, and the computer plays them.", "A game they reopen has a new code." };
        if (v.cut)
            s.lines.push_back("Cannot reach the meeting service.");
        s.buttons = { "Take over", "Leave game" };
        s.small = true;
        break;
    default:
        break;
    }
    return s;
}

std::string quoted(const std::string &text)
{
    std::string out = "\"";
    for (char c : text)
        if (c >= ' ' && c < 127 && c != '"' && c != '\\')
            out += c;
    return out + "\"";
}

bool write(const std::string &path, const std::string &text)
{
    return SDL_SaveFile(path.c_str(), text.data(), text.size());
}

/** Rewrites the data the dialog reads; reopens it when its buttons or size change, else only redraws the words. */
void show(const lom_net_view &v)
{
    Screen s = build(v);
    std::string layout, text = "openlom_net begin\r\n/on_title " + quoted(s.title) + " def\r\n/on_text[";
    for (const auto &line : s.lines)
        text += quoted(line);
    text += "]def\r\n/on_btn[";
    std::string wide;
    for (size_t i = 0; i < s.buttons.size(); i++) {
        const std::string &b = s.buttons[i];
        text += quoted(b);
        wide += b.size() > 9 ? "1 " : "0 ";
        layout += b + "|";
    }
    shown_buttons = s.buttons;
    text += "]def\r\n/on_wide[" + wide;
    text += std::string("]def\r\n/on_small ") + (s.full ? "2" : s.small ? "1" : "0") + " def\r\nend\r\n";
    layout += std::to_string(s.lines.size()) + (s.small ? "s" : "") + (s.full ? "f" : "") + (v.in_game ? "g" + std::to_string(v.day) : "");
    if (page == CLOSED)
        layout = "closed";
    if (layout == shown_layout && (page == CLOSED || text == shown_text))
        return;
    bool reopen = layout != shown_layout;
    shown_layout = layout;
    shown_text = text;
    write(data_path(), text);
    std::string run = "userdict /openlom_net known not{\"openlom/net-def.gs\"run}if\r\n"
                      "userdict /openlom_net known{openlom_net begin ";
    if (reopen)
        run += "on_drop ";
    if (page != CLOSED) {
        run += "\"openlom/net.gs\"run ";
        run += reopen ? "on_new on_dlg opendialog " : "on_draw ";
    }
    write(screen_script_path(), run + "end}if\r\n");
    lom_netplay_run("\"openlom/net-sync.gs\"run\n");
}

bool SDLCALL heard_key(void *, SDL_Event *e)
{
    if (!typing || e->type != SDL_EVENT_KEY_DOWN)
        return true;
    SDL_Keycode key = e->key.key;
    if ((e->key.mod & (SDL_KMOD_CTRL | SDL_KMOD_GUI)) && key == SDLK_V) {
        char *clip = SDL_GetClipboardText();
        char letters[LOM_CODE_LETTERS + 1] = "";
        if (clip)
            lom_code_paste(letters, clip);
        code = letters;
        SDL_free(clip);
    } else if ((key >= SDLK_A && key <= SDLK_Z) || key == SDLK_BACKSPACE) {
        char letters[LOM_CODE_LETTERS + 1] = "";
        SDL_strlcpy(letters, code.c_str(), sizeof letters);
        lom_code_key(letters, key == SDLK_BACKSPACE ? '\b' : 'a' + int(key - SDLK_A));
        code = letters;
    } else if (key == SDLK_RETURN) {
        actions.push_back("b0");
    }
    return true;
}

void go(Page to)
{
    if (to == MENU) {
        saved = lom_netplay_saved();
        picked = 0;
    }
    page = to;
    typing = to == JOIN;
    if (typing && !watching)
        watching = SDL_AddEventWatch(heard_key, nullptr);
    trouble.clear();
    listing = -1;
}

/** A run that carries the host's mods or files goes back to the player's own by starting again. */
bool restart_to_own_mods()
{
    if (!borrowed_run())
        return false;
    lom_mods_restart();
    go(CLOSED);
    show(lom_netplay_view());
    lom_netplay_run("endscreens\n");
    return true;
}

void back_to_main_menu()
{
    if (restart_to_own_mods())
        return;
    go(CLOSED);
    show(lom_netplay_view());
    lom_netplay_run("startmenudialog\n");
}

void next_choice()
{
    lom_netplay_choose(me);
}

void clicked_line(int i)
{
    bool choosing = page == HOST || page == JOIN || (page == LOBBY && !lom_netplay_view().resuming);
    int faith = page == HOST ? 0 : page == JOIN ? 2 : 4;
    bool levels = page == HOST || (page == LOBBY && !lom_netplay_view().resuming && lom_netplay_view().hosting);
    if (levels && i == (page == HOST ? 2 : 6)) {
        me.level = (me.level + 1) % 3;
        if (page == LOBBY)
            next_choice();
    } else if (choosing && (i == faith || i == faith + 1)) {
        if (i == faith)
            me.faith = (me.faith + 1) % 8;
        else
            me.cls = (me.cls + 1) % 3;
        if (page == LOBBY)
            next_choice();
    } else if ((page == HOST && i == 3) || (page == JOIN && i == 4) || (page == RESUME && i == 6)) {
        hide = !hide;
    } else if (page == RESUME && size_t(i) < saved.size() && i < 6) {
        picked = size_t(i);
    }
}

void clicked_button(int i)
{
    lom_net_view v = lom_netplay_view();
    switch (page) {
    case MENU:
        if (!lom_netplay_available())
            back_to_main_menu();
        else if (i == 0)
            go(HOST);
        else if (i == 1) {
            code.clear();
            go(JOIN);
        }
        else if (i == 2)
            back_to_main_menu();
        else
            go(RESUME);
        break;
    case HOST:
        if (i == 0) {
            me.ready = true;
            lom_netplay_host(new_code(), "", me, hide);
            go(LOBBY);
        } else {
            go(MENU);
        }
        break;
    case JOIN:
        if (i == 0) {
            if (code.empty()) {
                trouble = "Type the code first.";
                return;
            }
            me.ready = false;
            lom_netplay_join(code, me, hide);
            host_seen = SDL_GetTicks();
            go(LOBBY);
        } else {
            go(MENU);
        }
        break;
    case LOBBY: {
        std::string label = size_t(i) < shown_buttons.size() ? shown_buttons[i] : "";
        const std::string back = code + " " + std::to_string(me.faith) + " " + std::to_string(me.cls) + " " + std::to_string(int(hide));
        if (label == "Leave") {
            shop_cancel = true;
            shop_step();
            shop = IDLE;
            lom_netplay_leave(false);
            if (!restart_to_own_mods())
                go(MENU);
        } else if (label == "Cancel") {
            shop_cancel = true;
        } else if (label == "Try again") {
            shop = IDLE;
            if (v.can_get)
                shop_get(v.get, v.get_name);
            else
                shop_look();
        } else if (label == "Look in Get mods") {
            shop_look();
        } else if (label == "Get it" || label == "Update it") {
            shop_get(v.get, v.get_name);
        } else if (label == "Show all" || label == "More") {
            listing++;
        } else if (label == "Use original files") {
            /* The folder is only read; openlom keeps its own copy of the original files. */
            lom_known_find();
            char why[96] = "";
            if (!lom_known_borrow_found(why, sizeof why)) {
                trouble = why[0] ? why : "No untouched original files were found on this computer.";
                return;
            }
            std::string again = back;
            if (v.hosting) {
                const std::string seat = " " + std::to_string(me.faith) + " " + std::to_string(me.cls) + " " + std::to_string(int(hide));
                again = (v.resuming ? "resume" : "host") + seat;
                if (v.resuming)
                    SDL_setenv_unsafe("LOM_NET_RESUME", resuming_path.c_str(), 1);
            }
            lom_netplay_leave(false);
            SDL_setenv_unsafe("LOM_NET_REJOIN", again.c_str(), 1);
            lom_mods_restart();
            go(CLOSED);
            show(lom_netplay_view());
            lom_netplay_run("endscreens\n");
        } else if (label == "Get update") {
            if (!lom_mods_unattended() && !SDL_OpenURL("https://lordsofmagic.net/"))
                trouble = "The page could not be opened. Go to lordsofmagic.net.";
        } else if (label == "Match host and restart") {
            if (lom_netplay_match_and_restart()) {
                SDL_setenv_unsafe("LOM_NET_REJOIN", back.c_str(), 1);
                lom_known_keep_borrowed();
                lom_mods_restart();
                go(CLOSED);
                show(lom_netplay_view());
                lom_netplay_run("endscreens\n");
            }
        } else if (label == "Match host") {
            lom_netplay_follow();
        } else if (label == "Copy code") {
            trouble = SDL_SetClipboardText(shown_code(v.code).c_str()) ? "Code copied." : "The code could not be copied.";
        } else if (label == "Start") {
            lom_netplay_start();
        } else if (v.matched) {
            me.ready = !me.ready;
            lom_netplay_choose(me);
        }
        break;
    }
    case RESUME:
        if (i == 0 && picked < saved.size()) {
            me.ready = true;
            trouble = lom_netplay_cannot_resume(saved[picked].path);
            if (trouble.empty() && lom_netplay_host(new_code(), saved[picked].path, me, hide)) {
                resuming_path = saved[picked].path;
                go(LOBBY);
            }
        } else if (i == 1 && picked < saved.size()) {
            go(CONFIRM);
        } else if (i == 2) {
            go(MENU);
        }
        break;
    case CONFIRM:
        if (i == 0) {
            lom_netplay_delete(saved[picked].path);
            saved = lom_netplay_saved();
            picked = 0;
        }
        go(saved.empty() ? MENU : RESUME);
        break;
    case WAIT:
        lom_netplay_leave(true);
        if (!restart_to_own_mods())
            back_to_main_menu();
        break;
    case HOST_ALONE:
    case GUEST_ALONE:
        if (i == 0) {
            go(CLOSED);
            show(v);
            lom_netplay_take_over();
        } else {
            lom_netplay_leave(false);
            if (!restart_to_own_mods())
                back_to_main_menu();
        }
        break;
    default:
        break;
    }
}

/** Joins again with what Match host and restart left for this start, once. */
bool rejoin()
{
    const char *back = SDL_getenv("LOM_NET_REJOIN");
    char room[32];
    int faith, cls, hidden;
    bool ok = back && std::sscanf(back, "%31s %d %d %d", room, &faith, &cls, &hidden) == 4;
    SDL_unsetenv_unsafe("LOM_NET_REJOIN");
    if (!ok)
        return false;
    code = room;
    me.faith = faith;
    me.cls = cls;
    me.ready = false;
    hide = hidden != 0;
    if (code == "menu") {
        const char *why = SDL_getenv("LOM_NET_TROUBLE");
        const std::string told = why ? why : "";
        SDL_unsetenv_unsafe("LOM_NET_TROUBLE");
        go(MENU);
        trouble = told;
        return true;
    }
    if (code == "resume") {
        const char *kept = SDL_getenv("LOM_NET_RESUME");
        const std::string path = kept ? kept : "";
        SDL_unsetenv_unsafe("LOM_NET_RESUME");
        const std::string why = lom_netplay_cannot_resume(path);
        me.ready = true;
        if (why.empty() && lom_netplay_host(new_code(), path, me, hide)) {
            resuming_path = path;
            go(LOBBY);
        } else {
            go(MENU);
            go(RESUME);
            trouble = why;
        }
        return true;
    }
    if (code == "host") {
        me.ready = true;
        lom_netplay_host(new_code(), "", me, hide);
        go(LOBBY);
        return true;
    }
    lom_netplay_join(code, me, hide);
    host_seen = SDL_GetTicks();
    go(LOBBY);
    return true;
}

/** The lobby closed by itself. Borrowed settings are put back first, and the reason is told after the restart. */
void lobby_ended(const std::string &why)
{
    lom_netplay_leave(false);
    if (!borrowed_run()) {
        go(MENU);
        trouble = why;
        return;
    }
    SDL_setenv_unsafe("LOM_NET_REJOIN", "menu 0 0 0", 1);
    SDL_setenv_unsafe("LOM_NET_TROUBLE", why.c_str(), 1);
    restart_to_own_mods();
}

void act(const std::string &what)
{
    SDL_Log("net menu: %s on page %d", what.c_str(), page);
    if (what == "open") {
        lom_netplay_leave(false);
        code.clear();
        shown_layout.clear();
        if (!rejoin())
            go(MENU);
    } else if (what == "menu") {
        /* What the game's own Multiplay button does, so a restart to match the host ends up back in its room. */
        if (SDL_getenv("LOM_NET_REJOIN"))
            lom_netplay_run("userdict /openlom_multiplay{}put 0 1 6{newdlg exch getitem pop exch pop exch pop exch pop exch "
                            "newdlg getdialogdict /multiplayer_button get eq{userdict /openlom_multiplay 3 -1 roll put}{pop}ifelse}for "
                            "openlom_multiplay\n");
        else if (lom_netplay_view().in_game) {
            lom_netplay_leave(false);
            if (!restart_to_own_mods()) {
                go(CLOSED);
                shown_layout = "closed";
            }
        } else if (page == CLOSED && !lom_netplay_view().online) {
            restart_to_own_mods();
        }
    } else if (what == "esc") {
        if (page == HOST || page == JOIN || page == RESUME)
            go(MENU);
        else if (page == CONFIRM)
            go(RESUME);
        else if (page == MENU)
            back_to_main_menu();
        else
            shown_layout.clear();
    } else if (what.size() == 2 && what[0] == 'b') {
        clicked_button(what[1] - '0');
    } else if (what.size() == 2 && what[0] == 'l') {
        clicked_line(what[1] - '0');
    }
}

/** Test runs have no keyboard: the named file's letters are pushed as real key events. */
void typed_by_file()
{
    const char *path = std::getenv("LOM_NET_KEYS");
    if (!path || !typing)
        return;
    size_t size = 0;
    char *text = static_cast<char *>(SDL_LoadFile(path, &size));
    if (!text)
        return;
    SDL_RemovePath(path);
    if (size && text[0] == '=') {
        SDL_SetClipboardText(std::string(text + 1, size - 1).c_str());
        SDL_Event e = {};
        e.type = SDL_EVENT_KEY_DOWN;
        e.key.key = SDLK_V;
        e.key.mod = SDL_KMOD_CTRL;
        SDL_PushEvent(&e);
        size = 0;
    }
    for (size_t i = 0; i < size; i++) {
        if (!SDL_isalpha((unsigned char)text[i]) && text[i] != '<')
            continue;
        SDL_Event e = {};
        e.type = SDL_EVENT_KEY_DOWN;
        e.key.key = text[i] == '<' ? SDLK_BACKSPACE : SDLK_A + (SDL_toupper((unsigned char)text[i]) - 'A');
        SDL_PushEvent(&e);
    }
    SDL_free(text);
}

const char *asked(const char *name)
{
    static std::string path;
    if (!SDL_strcmp(name, "net.gs")) {
        path = data_path();
        return path.c_str();
    }
    if (!SDL_strcmp(name, "net-def.gs")) {
        SDL_Log("net menu: defining the screens again");
        path = lom_netplay_dir() + "/.netdef.gs";
        SDL_SaveFile(path.c_str(), DEFS, sizeof DEFS - 1);
        return path.c_str();
    }
    if (!SDL_strcmp(name, "net-sync.gs")) {
        path = screen_script_path();
        return path.c_str();
    }
    if (!SDL_strcmp(name, "net-own.gs")) {
        if (lom_mods_dir[0])
            lom_mods_write_again("", "");
        return nullptr;
    }
    /* The mods actions are dead while a match is loaded, so the screen asks first; a file that exists means no. */
    if (!SDL_strcmp(name, "net-lock.gs")) {
        if (!lom_netplay_view().online)
            return nullptr;
        path = lom_netplay_dir() + "/.locked";
        SDL_SaveFile(path.c_str(), "1\n", 2);
        return path.c_str();
    }
    if (!SDL_strncmp(name, "net-", 4)) {
        std::string what = name + 4;
        actions.push_back(what.substr(0, what.find('.')));
        asked_at = SDL_GetTicks();
    }
    return nullptr;
}

const char *script(size_t *len)
{
    static const std::string both = std::string(DEFS) + HOOK;
    *len = both.size();
    return both.c_str();
}
}

void lom_netplay_install_menu()
{
    lom_mods_net_script = script;
    lom_mods_net_asked = asked;
    lom_net_shelf = shelf;
}

bool lom_netmenu_typing() { return typing; }

bool lom_netmenu_panel() { return panel; }

/** Loading a state closes every dialog, so the next step opens ours again. */
void lom_netmenu_dropped()
{
    if (!shown_layout.empty() && shown_layout != "closed")
        shown_layout = "dropped";
}

void lom_netmenu_step()
{
    static bool inside;
    if (inside)
        return;
    inside = true;
    typed_by_file();
    shop_step();
    std::vector<std::string> now;
    /* A button acts on the press; rebuilding the dialog before the release would leave the engine holding it. */
    if (!actions.empty() && SDL_GetTicks() - asked_at > 300 && !(SDL_GetMouseState(nullptr, nullptr) & SDL_BUTTON_LMASK))
        now.swap(actions);
    for (const auto &what : now)
        act(what);
    lom_net_view v = lom_netplay_view();
    if (v.from_menu && v.in_game) {
        Page want = v.awaiting ? WAIT : v.fighting || v.my_turn || (v.hosting && v.away && !v.held) ? CLOSED : v.held && v.hosting ? HOST_ALONE : !v.peer && !v.hosting ? GUEST_ALONE : WAIT;
        if (want != page)
            go(want);
    } else if (page == LOBBY && !v.online) {
        lobby_ended(v.refusal);
    }
    panel = page >= WAIT;
    if (page != CLOSED || shown_layout != "closed")
        if (!v.creating || page == LOBBY)
            show(v);
    inside = false;
}
