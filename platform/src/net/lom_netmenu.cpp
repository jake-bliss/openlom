#include "lom_net_transport.h"
#include "lom_netplay.h"
#include "lom_netcode.h"
extern "C" {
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
    "/on_dlg 0 def /on_page 0 def /on_small 0 def /on_title\"\"def /on_text[]def /on_btn[]def /on_off[]def /on_wide[]def\r\n"
    "/on_tn[/on_t0 /on_t1 /on_t2 /on_t3 /on_t4 /on_t5 /on_t6 /on_t7 /on_t8]def /on_names[/on_b0 /on_b1 /on_b2 /on_b3]def /on_nr 0 def /on_nb 0 def\r\n"
    /* A greyed button keeps the frame's size and the label's font and place; only the stone is remapped. */
    "/on_grey{/on_gp 100 25 down_stonepanel def /on_gq 100 25 down_stonepanel def\r\n"
    "/on_xy 0 0 100 25 xywh def /on_xi 0 1 98 23 xywh def\r\n"
    "/on_dimbf on_gp on_gq on_gp 0 0 100 25 doodad on_gq 0 0 100 25 doodad on_xi on_xi on_xy on_xy buttonframeautofree def}def\r\n"
    "/on_line{EDITBOX_SCROLL 408 20\"\"0 standard_font_15 JUST_CENTER editbox}def\r\n"
    "/on_click{openlom_net begin \"openlom/net-l\"exch on_cat fileexists pop end}def\r\n"
    "/on_draw{openlom_net begin on_tbox on_title seteditboxtext\r\n"
    "0 1 on_nr 1 sub{/on_i exch def on_tn on_i get load on_text on_i get seteditboxtext}for on_dlg refreshdialog end}def\r\n"
    "/on_row{/on_i exch def on_tn on_i get on_line def}def\r\n"
    "/on_button{/on_i exch def on_off on_i get 1 eq{openlom_net /on_dimbf known not{on_grey}if}if\r\n"
    "on_names on_i get on_off on_i get 1 eq{on_dimbf}{on_wide on_i get 1 eq{on_wbf}{on_bf}ifelse}ifelse\r\n"
    "on_btn on_i get standard_font_15 button def}def\r\n"
    "/on_show{openlom_net begin\r\n"
    "/on_h on_small 1 eq{150}{390}ifelse def /on_w on_small 1 eq{640}{440}ifelse def /on_dx on_small 1 eq{100}{0}ifelse def\r\n"
    "/on_pg on_w on_h stonepanel def /on_bk on_pg 0 0 on_w on_h doodad def\r\n"
    "on_dlg on_bk setdialogbackground on_dlg on_small 1 eq{0 330}{100 44}ifelse dialogposition\r\n"
    "on_dlg 20 setmaxitems\r\n"
    "/on_tbox on_line def on_dlg on_tbox 16 on_dx add 10{}{}{}additem pop\r\n"
    "/on_nr on_text length def /on_nb on_btn length def\r\n"
    "0 1 on_nr 1 sub{on_row}for\r\n"
    "on_nr 0 gt{on_dlg on_t0 16 on_dx add 40{}{openlom_net /on_dlg get pop \"openlom/net-l0.gs\"fileexists pop}{}additem pop}if\r\n"
    "on_nr 1 gt{on_dlg on_t1 16 on_dx add 68{}{\"openlom/net-l1.gs\"fileexists pop}{}additem pop}if\r\n"
    "on_nr 2 gt{on_dlg on_t2 16 on_dx add 96{}{\"openlom/net-l2.gs\"fileexists pop}{}additem pop}if\r\n"
    "on_nr 3 gt{on_dlg on_t3 16 on_dx add 124{}{\"openlom/net-l3.gs\"fileexists pop}{}additem pop}if\r\n"
    "on_nr 4 gt{on_dlg on_t4 16 on_dx add 152{}{\"openlom/net-l4.gs\"fileexists pop}{}additem pop}if\r\n"
    "on_nr 5 gt{on_dlg on_t5 16 on_dx add 180{}{\"openlom/net-l5.gs\"fileexists pop}{}additem pop}if\r\n"
    "on_nr 6 gt{on_dlg on_t6 16 on_dx add 208{}{\"openlom/net-l6.gs\"fileexists pop}{}additem pop}if\r\n"
    "on_nr 7 gt{on_dlg on_t7 16 on_dx add 236{}{\"openlom/net-l7.gs\"fileexists pop}{}additem pop}if\r\n"
    "on_nr 8 gt{on_dlg on_t8 16 on_dx add 264{}{\"openlom/net-l8.gs\"fileexists pop}{}additem pop}if\r\n"
    "0 1 on_nb 1 sub{on_button}for\r\n"
    "/on_y0 on_small 1 eq{96}{308}ifelse def\r\n"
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

struct Screen {
    std::string title;
    std::vector<std::string> lines, buttons;
    bool small;
    unsigned off = 0;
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

Screen build(const lom_net_view &v)
{
    Screen s = { "", {}, {}, false };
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
        else if (note.empty() && v.peer)
            note = link;
        else if (note.empty() && !v.hosting && SDL_GetTicks() - host_seen > 8000)
            note = "Nobody is hosting that code. Ask your friend for the new one.";
        if (v.peer || v.hosting)
            host_seen = SDL_GetTicks();
        size_t cut = note.size() > 40 ? note.rfind(' ', 40) : std::string::npos;
        s.lines.push_back(note.substr(0, cut));
        s.lines.push_back(cut == std::string::npos ? "" : note.substr(cut + 1, 60));
        s.buttons = { v.hosting ? "Start" : v.mine.ready ? "Not ready" : "Ready", "Leave" };
        if (v.hosting)
            s.buttons.push_back("Copy code");
        s.off = can ? 0 : 1;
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
                                 : std::string("The ") + FAITHS[v.theirs.faith & 7] + " lord is playing. Day " + std::to_string(v.day) + ".";
        s.lines = { v.cut ? "Cannot reach the meeting service." : v.peer ? link : "Connecting..." };
        s.buttons = { "Leave game" };
        s.small = true;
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
    std::string off, wide;
    for (size_t i = 0; i < s.buttons.size(); i++) {
        const std::string &b = s.buttons[i];
        text += quoted(b);
        off += s.off >> i & 1 ? "1 " : "0 ";
        wide += b.size() > 14 ? "1 " : "0 ";
        layout += b + (s.off >> i & 1 ? "-|" : "|");
    }
    text += "]def\r\n/on_off[" + off + "]def\r\n/on_wide[" + wide;
    text += std::string("]def\r\n/on_small ") + (s.small ? "1" : "0") + " def\r\nend\r\n";
    layout += std::to_string(s.lines.size()) + (s.small ? "s" : "") + (v.in_game ? "g" + std::to_string(v.day) : "");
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
}

void back_to_main_menu()
{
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
        else if (i == 1)
            go(JOIN);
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
    case LOBBY:
        if (i == 1) {
            lom_netplay_leave(false);
            go(MENU);
        } else if (i == 2) {
            trouble = SDL_SetClipboardText(shown_code(v.code).c_str()) ? "Code copied." : "The code could not be copied.";
        } else if (v.hosting) {
            lom_netplay_start();
        } else if (v.matched) {
            me.ready = !me.ready;
            lom_netplay_choose(me);
        }
        break;
    case RESUME:
        if (i == 0 && picked < saved.size()) {
            me.ready = true;
            trouble = lom_netplay_cannot_resume(saved[picked].path);
            if (trouble.empty() && lom_netplay_host(new_code(), saved[picked].path, me, hide))
                go(LOBBY);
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
            back_to_main_menu();
        }
        break;
    default:
        break;
    }
}

void act(const std::string &what)
{
    SDL_Log("net menu: %s on page %d", what.c_str(), page);
    if (what == "open") {
        lom_netplay_leave(false);
        code.clear();
        shown_layout.clear();
        go(MENU);
    } else if (what == "menu") {
        if (lom_netplay_view().in_game) {
            lom_netplay_leave(false);
            go(CLOSED);
            shown_layout = "closed";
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
    std::vector<std::string> now;
    /* A button acts on the press; rebuilding the dialog before the release would leave the engine holding it. */
    if (!actions.empty() && SDL_GetTicks() - asked_at > 300 && !(SDL_GetMouseState(nullptr, nullptr) & SDL_BUTTON_LMASK))
        now.swap(actions);
    for (const auto &what : now)
        act(what);
    lom_net_view v = lom_netplay_view();
    if (v.from_menu && v.in_game) {
        Page want = v.fighting || v.my_turn || (v.hosting && v.away && !v.held) ? CLOSED : v.held && v.hosting ? HOST_ALONE : !v.peer && !v.hosting ? GUEST_ALONE : WAIT;
        if (want != page)
            go(want);
    } else if (page == LOBBY && !v.online) {
        std::string why = v.refusal;
        go(MENU);
        trouble = why;
    }
    panel = page >= WAIT;
    if (page != CLOSED || shown_layout != "closed")
        if (!v.creating || page == LOBBY)
            show(v);
    inside = false;
}
