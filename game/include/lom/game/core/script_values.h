#pragma once

extern int local_player_record_index;
enum ScriptTag {
    TAG_NULL = 0, TAG_INT = 1, TAG_FIXED = 2, TAG_FLOAT = 4, TAG_NAME = 5, TAG_PROC = 6,
    TAG_ARRAY = 7, TAG_STRING = 8, TAG_NATIVE = 9, TAG_MARK = 0xa, TAG_ARRAY_END = 0xb,
    TAG_DICT_END = 0xd, TAG_UNK_F = 0xf,
    TAG_LITERAL = 0x100,
    TAG_LITERAL_NAME = 0x105
};
enum ScriptError {
    ERR_NONE = 0, ERR_OOM = 2, ERR_STACK_FULL = 3, ERR_DICTSTACK_UNDERFLOW = 4,
    ERR_STACK_UNDERFLOW = 6, ERR_DICT_FULL = 0xd, ERR_BAD_TYPE = 0xe, ERR_UNDEFINED = 0x11,
    ERR_UNK_13 = 0x13, ERR_UNK_16_QUIT = 0x16
};
#include "../../types/script_value.h"
#include "../../types/script_containers.h"
#include "../../types/name_rec.h"
struct PairTable {
    const PairEntry *entries;
    int count;
    int init(const PairEntry *e);        
};
int script_value_decode(const ScriptValue *v, int *as_int, int *as_fixed, float *as_float);
int script_tag_is_exec_object(int tag);
#define VM_PUSH_FIELDS(vm, T, P) do { int _n = (vm)->sp; if (_n != 0) { _n--; (vm)->sp = _n; (vm)->stack[_n].tag = (T); lom_sv_put((vm)->stack[_n], (P)); } else { (vm)->throw_error(3); } } while (0) \
 \
 \
 \
 \
 \
 \
 \
 \
 \
 \

#define VM_PUSH_LOCALVAL(vm, T, P) do { ScriptValue _v; _v.tag = (T); lom_sv_put(_v, (P)); int _n = (vm)->sp; if (_n != 0) { _n--; (vm)->sp = _n; (vm)->stack[_n] = _v; } else { (vm)->throw_error(3); } } while (0) \
 \
 \
 \
 \
 \
 \
 \
 \
 \
 \
 \
 \

const char * __stdcall script_type_name(int tag);
int __cdecl script_value_equal(const ScriptValue *a, const ScriptValue *b);
int __cdecl script_sort_compare(const void *a, const void *b);
#define VM_PUSH_RAISE(vm, T, FIELD, VAL) \
    do { \
        if ((vm)->sp != 0) { \
            ScriptValue *s_ = (vm)->stack; \
            int n_ = (vm)->sp - 1; \
            (vm)->sp = n_; \
            s_[n_].tag = (T); \
            s_[n_].FIELD = (VAL); \
        } else { \
            (vm)->raise_error(3); \
        } \
    } while (0)
#define VM_PUSH_STRUCT(vm, V) \
    do { \
        if ((vm)->sp != 0) { \
            ScriptValue *s_ = (vm)->stack; \
            int n_ = (vm)->sp - 1; \
            (vm)->sp = n_; \
            s_[n_] = (V); \
        } else { \
            (vm)->raise_error(3); \
        } \
    } while (0)
#include "../../types/vm_file_slot.h"
#define VM_FILES(vm) ((VmFileSlot *)(vm))
extern char g_print_buf[];
extern char script_dbg_file[];
int __cdecl script_crt_548ec0(int a);
void __cdecl script_crt_548e10(int a);
#define VM_TOKEN_A9C(vm) ((vm)->undef_name.tag)
#define VM_TOKEN_AA0(vm) ((vm)->undef_name.i)
#define VM_TAG_EQ(vm, a, b) ((vm)->tag_eq((a), (b)))
extern char script_str_55e1b0[];
#define VM_POP_INTO(vm, a) \
    do { \
        if ((vm)->sp < (vm)->stack_limit) { \
            ScriptValue *_s = (vm)->stack; \
            int _n = (vm)->sp + 1; \
            (vm)->sp = _n; \
            (a) = _s[_n - 1]; \
        } else { \
            (vm)->throw_error(6); \
            (a).tag = 0; \
        } \
    } while (0)
extern "C" int strcmp(const char *, const char *);
extern "C" char *strcpy(char *, const char *);
extern "C" char *strchr(const char *, int);
extern "C" char *strcat(char *, const char *);
extern "C" int __cdecl strlen(const char *);
extern unsigned g_sort_tag;
extern int g_sort_payload;
extern char script_msg_55e368[];
extern char script_msg_55e384[];
extern char script_msg_55e3a0[];
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);
struct EngUnit;
struct EngKind7;
struct EngKind3;
struct EngDialog;
struct EngPlayer;
struct EngSprite;
struct EngObj498040;
extern char script_msg_555960[];
extern char script_msg_555968[];
extern char script_msg_555b78[];
extern char script_msg_5566f8[];
extern char script_msg_55c458[];
extern char script_msg_55c6f4[];
extern char script_msg_55d854[];
extern char c3_msg_573a98[];
extern "C" int __cdecl ftol_5394a0(void);
struct __attribute__((aligned(8))) EngPlayerRec { char b[7556]; char lom_gap_0[828]; };
extern EngPlayerRec g_players[16];
#include "../../types/eng_sprite.h"
void __cdecl c3_crt_53a790(const char *s);
extern char c3_str_55e7d0[];
#define VM_PUSH_INLINE VM_PUSH_FIELDS
#define VM_PUSH_VALUE VM_PUSH_LOCALVAL
extern ScriptValue g_autocalc_proc;
extern ScriptValue g_autocalc_should_proc;
extern ScriptValue g_newunit_proc;
extern ScriptValue g_go_callback;
extern ScriptValue g_endcombat_q_proc;
extern ScriptValue g_luckysurvivor_proc;
extern int g_walkpathpixels;
extern int g_wallpathpixels;
extern int g_combatcountdown;
extern int g_gocountdown;
extern int g_barter_attacker;
extern int g_barter_defender;
extern int g_objectofcombat;
extern int g_endcombatq_ticks;
extern int g_defending_faith;
extern int g_defending_walllevel;
extern int g_doorwaycalled;
extern unsigned char g_gate_state;
extern float g_gateheight;
extern float g_walkheight;
extern float g_wallheight;
extern int g_combat_a;
extern int g_combat_none;
extern int g_combat_opp;
extern char opsa_msg_55d854[];
extern char opsa_msg_55b488[];
extern char opsa_msg_55d7ac[];
extern char opsa_msg_55d7d0[];
#define OPSA_POP_RAISE(vm, a) \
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
extern char opsa_msg_573e54[];
extern char opsa_msg_573e68[];
extern char opsa_msg_55c92c[];
extern char opsa_msg_55c908[];
extern char opsa_msg_55c8e0[];
extern char opsa_msg_573970[];
extern char opsa_msg_573954[];
extern char opsa_msg_573af4[];
extern char opsa_msg_57398c[];
extern int g_playergo_mask;
extern int g_curslot;
extern char g_slotbytes[];
extern char opsa_msg_556710[];
extern char opsa_msg_557558[];
extern int g_spoils_a[];
extern int g_spoils_b[];
extern int g_spoils_pa;
extern int g_spoils_pb;
extern char opsa_msg_5577a0[];
extern char opsa_msg_55778c[];
extern int g_dialog_dirty;
extern char opsa_msg_555960[];
extern char g_slotbase[];
extern char opsa_msg_5743c4[];
#include "../../types/script_opsa.h"
extern int g_5aa130;
extern int g_5aa154;
extern int g_5aa1b8;
extern int g_5aa258;
extern int g_5aa7d0;
extern int g_5ae8b8;
extern int g_5ae8c4;
extern int map_grid_width;
extern int g_5ae9b8;
extern int g_5aec24;
extern int spell_count;
extern int g_5af0b4;
extern int g_5af0e0;
extern int g_5af0f4;
extern int current_turn;
extern int g_5af134;
extern int g_5af140;
extern int g_5af144;
extern ScriptValue g_5aa158;
extern ScriptValue g_5aa160;
extern ScriptValue g_5aa168;
extern ScriptValue g_5aa170;
extern ScriptValue g_5aa178;
extern ScriptValue g_5aa180;
extern ScriptValue g_5aa190;
extern ScriptValue g_5aa198;
extern ScriptValue g_5aa1a0;
extern ScriptValue g_5aa1a8;
extern ScriptValue g_5aa1b0;
extern ScriptValue g_5aa1bc;
extern ScriptValue enter_exit_progress_filename_proc;
extern ScriptValue g_5aa1fc;
extern ScriptValue g_5aa204;
extern ScriptValue g_5aa20c;
extern ScriptValue g_5aa214;
extern ScriptValue g_5aa21c;
extern ScriptValue g_5aa224;
extern ScriptValue g_5aa22c;
extern ScriptValue g_5aa234;
extern ScriptValue g_5aa23c;
extern ScriptValue g_5aa244;
extern ScriptValue g_5aa24c;
extern ScriptValue g_5aa6f0;
extern ScriptValue g_5aa6f8;
extern ScriptValue g_5aa700;
extern ScriptValue g_5aa708;
extern ScriptValue g_5ae8cc;
extern ScriptValue g_5ae8d4;
extern ScriptValue g_5ae8dc;
extern ScriptValue g_5aec28;
extern ScriptValue g_5aec30;
extern ScriptValue quest_reset_proc;
extern int combat_attacker_player;
extern int g_5577c8;
extern int combat_defender_player;
extern unsigned char g_583100;
extern char g_55b46c[];
extern char g_55b4c0[];
extern int g_5af0f8[];
extern char g_55b4d0[];
extern int g_5af180;
extern int g_5aeef4;
extern int g_5ae8e4;
extern int g_5ae9a0;
extern int g_5ae9a4;
extern int g_5ae9a8;
extern float max_slope;
extern char g_55cbe0[];
extern char g_55cbf4[];
extern int g_5af0e4;
extern int g_5af0e8;
extern int g_5aeef0;
extern int g_5ae9c4;
extern int *g_5ae970;
struct Rec400 { int f0; int f4; int f8; float fc; char pad[0x2e8 - 0x10]; int f2e8; char pad2[0x400 - 0x2ec]; };
extern Rec400 g_5a7d90[];
extern Rec400 g_5a8080[];
extern int g_5aa254;
