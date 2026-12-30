#include "lom_enhanced_game.h"
#include <SDL3/SDL.h>
#include <string.h>

/* Appended to a script of the game as it is read. Each asks "openlom:fix:<switch>" fileexists when it runs. */

static const char UNIT_HEAD[] =
    "\r\n"
    "true[/smallunitinfopanel /curr_unit_info /clearsmallunitinfopanel /fillspecificunitinfo /incombat /doodad /lbm\r\n"
    "/setitem /fileexists]{knownanywhere? and}forall\r\n"
    "{currentdict userdict begin /openlom_unit_home exch def\r\n"
    "/openlom_clear userdict /clearsmallunitinfopanel get def\r\n"
    "/openlom_blank_made false def\r\n"
    "/clearsmallunitinfopanel{openlom_clear\r\n";

static const char CLEAR_HEALTH[] =
    "\"openlom:fix:health_box\"fileexists{openlom_unit_home /curr_unit_info -1 put}if\r\n";

static const char CLEAR_PORTRAIT[] =
    "\"openlom:fix:battle_portrait\"fileexists{openlom_blank_made not{userdict /openlom_blank\r\n"
    "\"lbm/unitinfo.lbm\"lbm 0 0 1 1 doodad put userdict /openlom_blank_made true put}if\r\n"
    "smallunitinfopanel 0 openlom_blank 20 20{}{}{}setitem}if\r\n";

static const char CLEAR_END[] = "}def\r\n";

static const char FILL_HEALTH[] =
    "/openlom_fill userdict /fillspecificunitinfo get def\r\n"
    "/fillspecificunitinfo{\"openlom:fix:health_box\"fileexists\r\n"
    "{userdict /openlom_y 3 -1 roll put userdict /openlom_x 3 -1 roll put openlom_x openlom_y openlom_fill\r\n"
    "incombat{openlom_y -1 gt openlom_x -1 gt and{openlom_unit_home /curr_unit_info openlom_x put}if}if}\r\n"
    "{openlom_fill}ifelse}def\r\n";

static const char UNIT_TAIL[] =
    "\"openlom:said:ok:unitinfo\"fileexists pop\r\n"
    "end}\r\n"
    "{\"openlom:said:changed:unitinfo\"fileexists pop}ifelse\r\n";

static const char SAVE_CONFIRM[] =
    "\r\n"
    "true[/fileselector /fileexists /strcmp /strcat /build_statement]{knownanywhere? and}forall\r\n"
    "{userdict /fileselector known}{false}ifelse\r\n"
    "{userdict begin\r\n"
    "/openlom_save 12 dict def\r\n"
    "userdict /openlom_fileselector userdict /fileselector get put\r\n"
    "openlom_save /full 128 string put\r\n"
    "/openlom_savename\"\"def\r\n"
    "/openlom_save_done{dup type\"\"type eq{\"openlom:fix:save_confirm\"fileexists{/storydict knownanywhere?{\r\n"
    "dup userdict /openlom_savename 3 -1 roll put\r\n"
    "openlom_save /dir get openlom_save /full get cvs openlom_savename strcat\r\n"
    "openlom_save /full get fileexists{storydict begin /ask_yes_no_modal knownanywhere? end\r\n"
    "{{\"Replace the saved game\"openlom_savename\"with this one?\"}build_statement\r\n"
    "storydict begin ask_yes_no_modal end not{pop /null}if}if}if}if}if}if\r\n"
    "openlom_save /proc get exec}def\r\n"
    "/fileselector{\"openlom:fix:save_confirm\"fileexists\r\n"
    "{openlom_save /p 3 -1 roll put openlom_save /t 3 -1 roll put\r\n"
    "openlom_save /q 3 -1 roll put openlom_save /d 3 -1 roll put\r\n"
    "openlom_save /d get openlom_save /q get openlom_save /t get\r\n"
    "openlom_save /t get type\"\"type eq\r\n"
    "{openlom_save /t get\"Save Game\"strcmp 0 eq openlom_save /d get type\"\"type eq and}{false}ifelse\r\n"
    "{openlom_save /proc openlom_save /p get put openlom_save /dir openlom_save /d get put{openlom_save_done}}\r\n"
    "{openlom_save /p get}ifelse}if\r\n"
    "openlom_fileselector}def\r\n"
    "\"openlom:said:ok:save\"fileexists pop\r\n"
    "end}\r\n"
    "{/fileselector knownanywhere?{\"openlom:said:changed:save\"fileexists pop}if}ifelse\r\n";

static const char BATTLE_SAVE[] =
    "\r\n"
    "true[/fileselector /incombat /fileexists /strcmp /storydict]{knownanywhere? and}forall\r\n"
    "{userdict /fileselector known}{false}ifelse\r\n"
    "{userdict begin\r\n"
    "/openlom_battle 8 dict def\r\n"
    "userdict /openlom_battle_selector userdict /fileselector get put\r\n"
    "/fileselector{\"openlom:fix:new_keys\"fileexists incombat and\r\n"
    "{openlom_battle /p 3 -1 roll put openlom_battle /t 3 -1 roll put\r\n"
    "openlom_battle /q 3 -1 roll put openlom_battle /d 3 -1 roll put\r\n"
    "openlom_battle /t get type\"\"type eq{openlom_battle /t get\"Save Game\"strcmp 0 eq}{false}ifelse\r\n"
    "{/null openlom_battle /p get exec\r\n"
    "\"You can't save during a battle\"storydict begin open_messagebox_dialog end}\r\n"
    "{openlom_battle /d get openlom_battle /q get openlom_battle /t get openlom_battle /p get openlom_battle_selector}ifelse}\r\n"
    "{openlom_battle_selector}ifelse}def\r\n"
    "end}if\r\n";

static const char ALLY_WARN[] =
    "\r\n"
    "true[/do_combat /do_autocalc /meetdict /anythinglocation /anythingowner /getplayeraistatus\r\n"
    "/getdiplomaticlevel /cityat /buildingat /terrainspriteat /isgreattemple? /xy_to_x_y\r\n"
    "/isarmy? /iscity? /isbuilding? /isterrainsprite? /count\r\n"
    "/WANDERING_MONSTER_PLAYER /fileexists]{knownanywhere? and}forall\r\n"
    "{currentdict userdict begin /openlom_meet exch def\r\n"
    "/openlom_combat openlom_meet /do_combat get def\r\n"
    "/openlom_autocalc openlom_meet /do_autocalc get def\r\n"
    "/openlom_site{openlom_d anythinglocation xy_to_x_y cityat -1 gt{true}\r\n"
    "{openlom_d anythinglocation xy_to_x_y buildingat -1 gt{true}\r\n"
    "{openlom_d anythinglocation xy_to_x_y terrainspriteat dup -1 gt{isgreattemple?}{pop false}ifelse}ifelse}ifelse}def\r\n"
    "/openlom_favored{openlom_site{\r\n"
    "userdict /openlom_owner openlom_d anythingowner put\r\n"
    "userdict /openlom_self openlom_a anythingowner put\r\n"
    "openlom_owner -1 gt openlom_owner WANDERING_MONSTER_PLAYER ne and openlom_owner openlom_self ne and\r\n"
    "openlom_self currentuser eq and currentuser getplayeraistatus 0 eq and\r\n"
    "{diplomacydict begin openlom_owner openlom_self getdiplomaticlevel end 189 gt}{false}ifelse}{false}ifelse}def\r\n"
    "/openlom_valid{userdict /openlom_a get type 0 type eq userdict /openlom_d get type 0 type eq and\r\n"
    "{openlom_a isarmy?{openlom_d isarmy? openlom_d iscity? or openlom_d isbuilding? or openlom_d isterrainsprite? or}\r\n"
    "{false}ifelse}{false}ifelse}def\r\n"
    "/openlom_question{/storydict knownanywhere?{storydict begin /ask_yes_no_modal knownanywhere?\r\n"
    "{count userdict exch /openlom_qdepth exch put\r\n"
    "\"The owner favors you. This attack is an act of war. Do you wish to proceed?\"ask_yes_no_modal\r\n"
    "count openlom_qdepth gt{{}{userdict /openlom_ok false put}ifelse}if}if end}if}def\r\n"
    "/openlom_ask{userdict begin /openlom_d exch def /openlom_a exch def /openlom_ok true def end\r\n"
    "count userdict exch /openlom_depth exch put\r\n"
    "openlom_valid{/diplomacydict knownanywhere?{openlom_favored{openlom_question}if}if}if\r\n"
    "{count openlom_depth le{exit}if pop}loop openlom_ok}def\r\n"
    "/openlom_go{\"openlom:fix:ally_warn\"fileexists\r\n"
    "{/meetdict knownanywhere?{meetdict type userdict type eq{meetdict /attacker known meetdict /defender known and}{false}ifelse}\r\n"
    "{false}ifelse{meetdict /attacker get meetdict /defender get openlom_ask}{true}ifelse}{true}ifelse}def\r\n"
    "openlom_meet /do_combat{openlom_go{openlom_combat}if}put\r\n"
    "openlom_meet /do_autocalc{openlom_go{openlom_autocalc}if}put\r\n"
    "\"openlom:said:ok:encounter\"fileexists pop\r\n"
    "end}\r\n"
    "{\"openlom:said:changed:encounter\"fileexists pop}ifelse\r\n";

static const char ALLY_BARTER[] =
    "\r\n"
    "true[/barterattack /barterattackautocalc /getbarterarmy /fileexists /systemdict /cvx]{knownanywhere? and}forall\r\n"
    "{userdict /openlom_barterattack /barterattack load put\r\n"
    "userdict /openlom_barterautocalc /barterattackautocalc load put\r\n"
    "userdict /openlom_barter_go{\"openlom:fix:ally_warn\"fileexists userdict /openlom_ask known and\r\n"
    "{count userdict exch /openlom_bdepth exch put\r\n"
    "/GIVE knownanywhere? /GET knownanywhere? and{GIVE getbarterarmy GET getbarterarmy}if\r\n"
    "count openlom_bdepth 2 add eq{openlom_ask}{{count openlom_bdepth le{exit}if pop}loop true}ifelse}{true}ifelse}put\r\n"
    "userdict /openlom_attack{openlom_barter_go{openlom_barterattack}if}put\r\n"
    "userdict /openlom_autoattack{openlom_barter_go{openlom_barterautocalc}if}put\r\n"
    "systemdict /barterattack /openlom_attack cvx put\r\n"
    "systemdict /barterattackautocalc /openlom_autoattack cvx put\r\n"
    "\"openlom:said:ok:trade\"fileexists pop}\r\n"
    "{\"openlom:said:changed:trade\"fileexists pop}ifelse\r\n";

static const char KEYS_HEAD[] =
    "\r\n"
    "true[/addhotkey /gethotkey /incombat /rotatemap /fileexists /getmultiplayerflag /cancelordermode /storydict /sysdlg]\r\n"
    "{knownanywhere? and}forall\r\n"
    "{userdict begin\r\n"
    "/openlom_keys 16 dict def\r\n"
    "/openlom_bound{gethotkey dup type 0 type eq{pop{}}if}def\r\n"
    "/openlom_order{dup length 2 eq{1 get /startordermode cvx eq}{pop false}ifelse}def\r\n"
    "/openlom_menu{dup length 7 eq{dup 2 get /incombat cvx eq 1 index 3 get /not cvx eq and 1 index 4 get /and cvx eq and\r\n"
    "exch 6 get /if cvx eq and}{pop false}ifelse}def\r\n"
    "/openlom_chart{dup length 4 eq{dup 0 get /getmultiplayerflag cvx eq exch 2 get dup type{}type eq\r\n"
    "{dup length 5 eq{2 get /hotkey_dlg cvx eq}{pop false}ifelse}{pop false}ifelse and}{pop false}ifelse}def\r\n"
    "/openlom_story{/storydict knownanywhere?{storydict type userdict type eq{storydict begin\r\n"
    "/story_dlg knownanywhere? /open_generic_story_dialog knownanywhere? and\r\n"
    "/messagebox_dlg_dict_bigger knownanywhere? and /dialogisopen? knownanywhere? and end}{false}ifelse}{false}ifelse}def\r\n";

static const char KEY_GUARD[] =
    "openlom_keys /guarded 0 put\r\n"
    "openlom_keys /ga ASCII_VAL 65 openlom_bound put\r\n"
    "openlom_keys /ga get openlom_order{openlom_keys /guarded 1 put\r\n"
    "ASCII_VAL 65{\"openlom:fix:key_guard\"fileexists incombat not and not{openlom_keys /ga get exec}if}addhotkey}\r\n"
    "{\"openlom:said:kept:A\"fileexists pop}ifelse\r\n"
    "openlom_keys /gal ASCII_VAL 97 openlom_bound put\r\n"
    "openlom_keys /gal get openlom_order{openlom_keys /guarded 1 put\r\n"
    "ASCII_VAL 97{\"openlom:fix:key_guard\"fileexists incombat not and not{openlom_keys /gal get exec}if}addhotkey}\r\n"
    "{\"openlom:said:kept:a\"fileexists pop}ifelse\r\n"
    "openlom_keys /gd ASCII_VAL 68 openlom_bound put\r\n"
    "openlom_keys /gd get openlom_order{openlom_keys /guarded 1 put\r\n"
    "ASCII_VAL 68{\"openlom:fix:key_guard\"fileexists incombat not and not{openlom_keys /gd get exec}if}addhotkey}\r\n"
    "{\"openlom:said:kept:D\"fileexists pop}ifelse\r\n"
    "openlom_keys /gdl ASCII_VAL 100 openlom_bound put\r\n"
    "openlom_keys /gdl get openlom_order{openlom_keys /guarded 1 put\r\n"
    "ASCII_VAL 100{\"openlom:fix:key_guard\"fileexists incombat not and not{openlom_keys /gdl get exec}if}addhotkey}\r\n"
    "{\"openlom:said:kept:d\"fileexists pop}ifelse\r\n"
    "openlom_keys /guarded get 1 eq{\"openlom:said:ok:guard\"fileexists pop}{\"openlom:said:bound:guard\"fileexists pop}ifelse\r\n";

static const char NEW_KEYS[] =
    "openlom_keys /turns VK_VAL 33 openlom_bound length 0 eq VK_VAL 34 openlom_bound length 0 eq and put\r\n"
    "openlom_keys /turns get{\r\n"
    "VK_VAL 33{\"openlom:fix:new_keys\"fileexists incombat and{270 rotatemap}if}addhotkey\r\n"
    "VK_VAL 34{\"openlom:fix:new_keys\"fileexists incombat and{90 rotatemap}if}addhotkey}\r\n"
    "{\"openlom:said:kept:PageUp and PageDown\"fileexists pop}ifelse\r\n"
    "openlom_keys /esc ASCII_VAL 27 openlom_bound put\r\n"
    "openlom_keys /escape openlom_keys /esc get dup length 0 eq{pop true}{openlom_menu}ifelse put\r\n"
    "openlom_keys /escape get{\r\n"
    "ASCII_VAL 27{\"openlom:fix:new_keys\"fileexists incombat and getmultiplayerflag not and\r\n"
    "{/spelsel_dict knownanywhere?{spelsel_dict begin spelsel_dialog dialogisopen? end}{false}ifelse\r\n"
    "{spelsel_dict begin spelsel_dialog closedialog end}\r\n"
    "{\"openlom:armed\"fileexists{cancelordermode}if}ifelse}\r\n"
    "{openlom_keys /esc get exec}ifelse}addhotkey}\r\n"
    "{\"openlom:said:kept:Esc\"fileexists pop}ifelse\r\n"
    "openlom_keys /help VK_VAL 112 openlom_bound put\r\n"
    "openlom_keys /listed openlom_keys /help get dup length 0 eq{pop true}{openlom_chart}ifelse\r\n"
    "openlom_keys /turns get and openlom_keys /escape get and put\r\n"
    "openlom_keys /listed get{\r\n"
    "VK_VAL 112{\"openlom:fix:new_keys\"fileexists getmultiplayerflag not and{openlom_story}{false}ifelse\r\n"
    "{storydict begin story_dlg dialogisopen? not{/after_close_story_dialog{}def\r\n"
    "/story_dialog_text\"Esc options. Ctrl+S save, Ctrl+L load, Ctrl+X quit.\\nZ X C map views. E end turn. + - armies. R roster, Q quests, I intelligence.\\n. , / game speed.\\nBattle: Space pause, 0-9 groups (Shift sets), A attack, D defend, PageUp PageDown turn, Ctrl+click one unit.\"def\r\n"
    "/portrait_unit_type -1 def /activeterrainsprite -1 def /activeterrainspritetype -1 def\r\n"
    "/story_dlg_dict messagebox_dlg_dict_bigger def open_generic_story_dialog}if end}{openlom_keys /help get exec}ifelse}addhotkey}\r\n"
    "{\"openlom:said:kept:F1\"fileexists pop}ifelse\r\n"
    "openlom_keys /turns get openlom_keys /escape get or openlom_keys /listed get or\r\n"
    "{\"openlom:said:ok:keys\"fileexists pop}{\"openlom:said:bound:keys\"fileexists pop}ifelse\r\n";

static const char KEYS_TAIL[] =
    "end}\r\n"
    "{/addhotkey knownanywhere?{\r\n";

static const char CHANGED_GUARD[] = "\"openlom:said:changed:guard\"fileexists pop\r\n";
static const char CHANGED_KEYS[] = "\"openlom:said:changed:keys\"fileexists pop\r\n";
static const char KEYS_END[] = "}if}ifelse\r\n";

static const char PEGASUS[] =
    "\r\n"
    "true[/makearmydict /unittypedict /fileexists]{knownanywhere? and}forall\r\n"
    "{makearmydict /faithdecks known unittypedict /licr3 known and unittypedict /licr4 known and}{false}ifelse\r\n"
    "{makearmydict /faithdecks get dup length 7 gt{7 get dup length 0 gt{0 get length 1 gt}{pop false}ifelse}{pop false}ifelse}{false}ifelse\r\n"
    "{makearmydict begin\r\n"
    "/openlom_decks faithdecks def\r\n"
    "/openlom_pegasus openlom_decks 7 get 0 get 1 get def\r\n"
    "openlom_pegasus unittypedict /licr3 get eq\r\n"
    "{/openlom_brownie unittypedict /licr4 get def\r\n"
    "/faithdecks{openlom_decks 7 get 0 get 1 \"openlom:fix:pegasus\"fileexists{openlom_brownie}{openlom_pegasus}ifelse put openlom_decks}def\r\n"
    "\"openlom:said:ok:pegasus\"fileexists pop}\r\n"
    "{\"openlom:said:changed:pegasus\"fileexists pop}ifelse\r\n"
    "end}\r\n"
    "{/makearmydict knownanywhere?{\"openlom:said:changed:pegasus\"fileexists pop}if}ifelse\r\n";

static const char DONE[] =
    "\r\n"
    "/fileexists knownanywhere?{\"openlom:said:done\"fileexists pop}if\r\n";

static char at_end[sizeof SAVE_CONFIRM + sizeof BATTLE_SAVE + sizeof KEYS_HEAD + sizeof KEY_GUARD + sizeof NEW_KEYS + sizeof KEYS_TAIL +
                   sizeof CHANGED_GUARD + sizeof CHANGED_KEYS + sizeof KEYS_END + sizeof PEGASUS + sizeof DONE];
static char at_unit[sizeof UNIT_HEAD + sizeof CLEAR_HEALTH + sizeof CLEAR_PORTRAIT + sizeof CLEAR_END + sizeof FILL_HEALTH +
                    sizeof UNIT_TAIL];

static void add(char *to, size_t cap, const char *text, int on)
{
    if (on) SDL_strlcat(to, text, cap);
}

/* A dialog's own dictionary can hide an operator ("index" in the lord editor), so what runs while one is open
   names none it may define. A switch that is off appends nothing, so turning one on reaches its script at the next start. */
static int hook(lom_fix_id fix)
{
    int on = lom_fix(fix);
    if (on) lom_fix_hooked(fix);
    return on;
}

/* The boot script's end comes after every script it loads, whichever files those are: procedures and keys are taken
   there by name. The others are appended to the file they change, before any later script can keep the old procedure. */
static const char *boot_end(void)
{
    int save = hook(FIX_SAVE_CONFIRM), guard = hook(FIX_KEY_GUARD), keys = hook(FIX_NEW_KEYS), pegasus = hook(FIX_PEGASUS);
    at_end[0] = 0;
    add(at_end, sizeof at_end, SAVE_CONFIRM, save);
    add(at_end, sizeof at_end, BATTLE_SAVE, keys);
    add(at_end, sizeof at_end, KEYS_HEAD, guard || keys);
    add(at_end, sizeof at_end, KEY_GUARD, guard);
    add(at_end, sizeof at_end, NEW_KEYS, keys);
    add(at_end, sizeof at_end, KEYS_TAIL, guard || keys);
    add(at_end, sizeof at_end, CHANGED_GUARD, guard);
    add(at_end, sizeof at_end, CHANGED_KEYS, keys);
    add(at_end, sizeof at_end, KEYS_END, guard || keys);
    add(at_end, sizeof at_end, PEGASUS, pegasus);
    add(at_end, sizeof at_end, DONE,
        save || guard || keys || pegasus || lom_fix(FIX_HEALTH_BOX) || lom_fix(FIX_BATTLE_PORTRAIT) || lom_fix(FIX_ALLY_WARN));
    return at_end;
}

static const char *unit_panel(void)
{
    int health = hook(FIX_HEALTH_BOX), portrait = hook(FIX_BATTLE_PORTRAIT);
    at_unit[0] = 0;
    add(at_unit, sizeof at_unit, UNIT_HEAD, health || portrait);
    add(at_unit, sizeof at_unit, CLEAR_HEALTH, health);
    add(at_unit, sizeof at_unit, CLEAR_PORTRAIT, portrait);
    add(at_unit, sizeof at_unit, CLEAR_END, health || portrait);
    add(at_unit, sizeof at_unit, FILL_HEALTH, health);
    add(at_unit, sizeof at_unit, UNIT_TAIL, health || portrait);
    return at_unit;
}

const char *lom_enhanced_append(const char *archive, const char *member, size_t *len)
{
    const char *text = NULL;
    if (SDL_strcasecmp(archive, "gs.mpq") || !lom_enhanced_possible()) return NULL;
    if (!SDL_strcasecmp(member, "start.gs")) {
        lom_fix_scripts_begin();
        text = boot_end();
    } else if (!SDL_strcasecmp(member, "gs\\dlg\\unitinfo.gs")) {
        text = unit_panel();
    } else if (!SDL_strcasecmp(member, "gs\\bumper.gs")) {
        if (hook(FIX_ALLY_WARN)) text = ALLY_BARTER;
    } else if (!SDL_strcasecmp(member, "gs\\encountr.gs")) {
        if (hook(FIX_ALLY_WARN)) text = ALLY_WARN;
    }
    if (!text || !text[0]) return NULL;
    *len = SDL_strlen(text);
    return text;
}
