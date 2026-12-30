#pragma once
#include "../../types/sound_manager.h"
#include <stdlib.h>
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
extern "C" __declspec(dllimport) int __stdcall MessageBeep(unsigned);
struct NetObj {
    virtual void s0();
    virtual void s1();
    virtual int create_game(char *s);
    virtual int join_game(int n);
    virtual int modem_create(char *s);
    virtual int modem_dial(char *s);
    virtual int enum_computers();
    virtual int enum_games();
    virtual int select_provider(int n);
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual int enum_providers();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void lock_game();
    virtual void s23();
    virtual void s24();
    virtual int get_provider_bg(int n);
    virtual void set_provider_bg(int n, int v);
    virtual int get_provider_tex(int n);
    virtual void set_provider_tex(int n, int v);
    char pad100[0xfc];
    char lom_gap_0[12]; int num_computers;
    char pad104[0x36c - 0x104];
    int num_games;
};
extern NetObj *network_session;
#define OPSD_POP_RAISE(vm, a) \
    do { \
        if ((vm)->sp < (vm)->stack_limit) { \
            ScriptValue *_s = (vm)->stack; \
            int _n = (vm)->sp + 1; \
            (vm)->sp = _n; \
            (a) = _s[_n - 1]; \
        } else { \
            (vm)->raise_error(6); \
            (a).tag = 0; \
        } \
    } while (0)
struct SndVt {
    void *pad[9];
    int (__stdcall *get_flags)(void *self, unsigned *flags);
};
struct SndObj { SndVt *vt; };
struct SndEnt { int id; char pad[0x18]; };
struct DispRec {
    char mode;
    int f4, f8, fc, f10, f14, f18;
    void reset() __asm__("__ZN5G7Rec7f4a1e10Ev");
};
extern char g_5578e0[];
extern char g_557f6c[];
extern int g_55b578;
extern int g_55c330;
extern int g_55c334;
extern int g_55cb30[];
extern char g_55d454[];
extern char * g_55d600;
extern int container_drag_state;
extern int net_tick;
extern int g_5835dc;
extern int g_5835ec;
extern int g_583738;
extern int g_5843e4;
extern ScriptValue g_5843e8;
extern ScriptValue net_checksum_proc;
extern ScriptValue net_game_select_callback;
extern ScriptValue g_584400;
extern ScriptValue scenario_name_proc;
extern ScriptValue exit_message_proc;
extern int net_current_screen;
extern ScriptValue assign_leader_callback;
extern ScriptValue open_wait_net_dialog_proc;
extern ScriptValue g_584438;
extern int g_584cb0;
extern int ui_hotkeys_enabled;
extern int net_multiplayer_flag;
extern SoundManager g_585408;
extern SndEnt g_5854fc[];
extern int g_5863b8;
extern int g_58676c;
extern int g_586770;
extern int g_586774;
extern int g_586778;
extern int ambient_volume_setting;
extern int g_586780;
extern int g_586784;
extern int g_586798;
extern char * g_58679c;
extern void *snd_directsound;
extern int current_dialog_id;
extern int current_dialog_item_index;
extern int local_player_record_index;
extern char g_5a8084[];
extern int g_5a8088[];
extern int g_5a8094[];
extern int g_5a9de0;
extern int g_5a9e08;
extern int g_5a9e0c;
extern ScriptValue g_5a9e44;
extern ScriptValue g_5a9e4c;
extern int g_5a9eb4;
extern int g_5a9eb8;
extern int g_5a9ed0;
extern int g_5a9ed4;
extern int g_5a9ed8;
extern int g_5a9edc;
extern int g_5a9ee0;
extern int g_5a9ee4;
extern int g_5a9ee8;
extern char g_5aa67e[];
extern int g_5ccabc;
extern ScriptValue g_5cd190;
extern short g_5cd1ac[];
extern int won_enabled_flag;
