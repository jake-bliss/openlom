#pragma once
#include "../../types/sound_manager.h"
#include "../core/engine_protos.h"
 
#pragma once

#include "../records/TileDefs.h"

#include "../../types/map.h"

#include "../../types/game_state.h"

extern GameState g_state;                        

void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");     
void *__stdcall eng_dbg_alloc(int, const char *, int, int) __asm__("_lom_storm_SMemAlloc");
int __cdecl eng_fwrite(const void *p, int size, int n, void *fp);    
int __cdecl eng_fread(void *p, int size, int n, void *fp);           
void __cdecl eng_free(void *p);                  

#define ENG_FREE(p) do { if ((p) != 0) eng_dbg_free((p), eng_dbg_file, 0x3f6, 0); } while (0)

#include "../records/Holder6.h"

#include "../../types/army.h"

#include "../records/BldgC.h"

#include "../records/Cls9.h"

#include "../records/Cls7.h"

#include "../records/Cls4.h"

#include "../records/City.h"

#include "../records/Elem0c.h"
#include "../records/Cls50.h"

#pragma once

inline void vm_push_valarg(GameScript *vm, ScriptValue v)
{
    if (vm->sp != 0) {
        ScriptValue *s = vm->stack;
        int n = vm->sp - 1;
        vm->sp = n;
        s[n] = v;
        return;
    }
    vm->throw_error(3);
}
inline ScriptValue vm_pop_raise(GameScript *vm)
{
    ScriptValue v;
    if (vm->sp < vm->stack_limit) {
        ScriptValue *s = vm->stack;
        int n = vm->sp + 1;
        vm->sp = n;
        v = s[n - 1];
        return v;
    }
    vm->raise_error(6);
    v.tag = 0;
    return v;
}
static inline int vm_num(const ScriptValue &v, double *out)
{
    switch (v.tag & 0xff) {
    case 1: *out = v.i; return 1;
    case 2: *out = v.i * (1.0 / 256.0); return 1;
    case 4: *out = v.f; return 1;
    }
    return 0;
}
static inline int vm_decode_all3(const ScriptValue *p, int *oi, int *of, float *ff)
{
    switch (p->tag & 0xff) {
    case 1:
        *oi = lom_cld(8, &(p->i));
        *of = *oi << 8;
        *ff = (float)*oi;
        return 1;
    case 2:
        *of = lom_cld(8, &(p->i));
        *oi = *of >> 8;
        *ff = (float)*of * (1.0 / 256.0);
        return 1;
    case 4:
        *ff = p->f;
        *of = (int)(*ff * 256.0);
        *oi = (int)*ff;
        return 1;
    }
    return 0;
}
static inline int vm_decode_tagpayload(int tag, int payload, int *oi, int *of, float *ff)
{
    switch (tag) {
    case 1:
        *oi = payload;
        *of = *oi << 8;
        *ff = (float)*oi;
        return 1;
    case 2:
        *of = payload;
        *oi = *of >> 8;
        *ff = (float)*of * (1.0 / 256.0);
        return 1;
    case 4:
        *ff = *(float *)&payload;
        *of = (int)(*ff * 256.0);
        *oi = (int)*ff;
        return 1;
    }
    return 0;
}
static inline int vm_decode_int_float(const ScriptValue *p, int *oi, float *ff)
{
    switch (p->tag & 0xff) {
    case 1:
        *oi = lom_cld(8, &(p->i));
        *ff = (float)*oi;
        return 1;
    case 2:
        *oi = p->i >> 8;
        *ff = (float)p->i * (1.0 / 256.0);
        return 1;
    case 4:
        *ff = p->f;
        *oi = (int)*ff;
        return 1;
    }
    return 0;
}

static inline int vm_conv_int(const ScriptValue &v, int *o)
{
    switch (v.tag & 0xff) {
    case 1: *o = lom_cld(8, &(v.i)); return 1;
    case 2: *o = v.i >> 8; return 1;
    case 4: *o = (int)v.f; return 1;
    }
    return 0;
}

static inline void vm_push_tp(GameScript *vm, unsigned t, int p)
{
    if (vm->sp != 0) {
        ScriptValue *s = vm->stack;
        int n = vm->sp - 1;
        vm->sp = n;
        lom_cst(8, &(s[n].tag),  (t));
        lom_cst(8, &(s[n].i),  (p));
        return;
    }
    vm->throw_error(3);
}

void *__stdcall script_dbg_alloc(int size, const char *file, int line, int z);   
void __stdcall script_dbg_free(void *p, const char *file, int line, int z);      

static inline int vmc_dec_int(const ScriptValue *p, int *oi)
{
    switch (p->tag & 0xff) {
    case 1: *oi = lom_cld(8, &(p->i)); return 1;
    case 2: *oi = p->i >> 8; return 1;
    case 4: *oi = (int)p->f; return 1;
    }
    return 0;
}
static inline int vmc_dec_int_v(ScriptValue p, int *oi)
{
    switch (p.tag & 0xff) {
    case 1: *oi = p.i; return 1;
    case 2: *oi = p.i >> 8; return 1;
    case 4: *oi = (int)p.f; return 1;
    }
    return 0;
}
static inline int vmc_decode_v(ScriptValue p, int *a, int *b, float *c)
{
    return script_value_decode(&p, a, b, c);
}
static inline int vmc_dec_int_tp(unsigned tag, int payload, int *oi)
{
    switch (tag & 0xff) {
    case 1: *oi = payload; return 1;
    case 2: *oi = payload >> 8; return 1;
    case 4: *oi = (int)*(float *)&payload; return 1;
    }
    return 0;
}
static inline ScriptDictEntry *vmc_find(GameScript *vm, ScriptDict *d, unsigned tag, int key)
{
    int t = tag & 0xff;
    NameRec *rec;
    if (t == 5) {
        rec = vm->names[key];
        if (d == vm->dict_stack[vm->dict_capacity - 1] && key >= 0 && key < d->count && d->entries[key].key.i == key) {
            rec->cache_dict = d;
            rec->cache_index = key;
            return &d->entries[key];
        }
        if (d == rec->cache_dict && rec->cache_index < d->count) {
            ScriptDictEntry *e = &d->entries[rec->cache_index];
            if (e->key.i == key && (e->key.tag & 0xff) == 5)
                return e;
        }
        if (d->max_key < 0)
            return 0;
        if (key < d->min_key)
            return 0;
        if (key > d->max_key)
            return 0;
    } else {
        rec = 0;
    }
    for (int i = 0; i < d->count; i++) {
        ScriptDictEntry *e = &d->entries[i];
        if (e->key.i == key && (e->key.tag & 0xff) == t) {
            if (rec) {
                rec->cache_dict = d;
                rec->cache_index = i;
            }
            return e;
        }
    }
    return 0;
}

extern int __fastcall vmc_41da00(GameScript *vm);

int __cdecl c3_sprintf(char *buf, const char *fmt, ...);     
    
#define vm_push_value vm_push_valarg
#define vm_decode vm_decode_all3
#define vm_decode_t vm_decode_tagpayload
#define vm_decode_if vm_decode_int_float

#pragma intrinsic(strcmp, strcpy, strlen)

static inline void opsa_push_float(GameScript *vm, float f)
{
    int n = vm->sp;
    ScriptValue v;
    v.tag = 4;
    v.f = f;
    if (n != 0) {
        n--;
        vm->sp = n;
        vm->stack[n] = v;
    } else {
        vm->throw_error(3);
    }
}

static inline ScriptValue opsa_pop_raise(GameScript *vm)
{
    ScriptValue v;
    if (vm->sp < vm->stack_limit) {
        ScriptValue *s = vm->stack;
        int n = vm->sp + 1;
        vm->sp = n;
        v = s[n - 1];
        return v;
    }
    vm->raise_error(6);
    v.tag = 0;
    return v;
}

extern "C" void *memset(void *, int, unsigned);
#pragma intrinsic(memset)

#pragma intrinsic(sqrt)
#include "../records/K31Map.h"

#include "../records/LoB.h"
extern LoB region_map;
 
inline int same_region(unsigned f, int la, int le)
{
    if (f & 0x100000)
        return 1;
    int t = f & 0x40000;
    if (t && (f & 0x80000))
        return 1;
    if (t) {
        if (region_map.ready == 0)
            region_map.region_map_label_connectivity();
        if (la >= 0 && le >= 0 && la < region_map.n && le < region_map.n)
            return region_map.eqb(la, le);
        return 0;
    }
    if (f & 0x80000) {
        if (region_map.ready == 0)
            region_map.region_map_label_connectivity();
        if (la >= 0 && le >= 0 && la < region_map.n && le < region_map.n)
            return region_map.eqc(la, le);
        return 0;
    }
    return 0;
}

#include "../records/Sp60.h"
#include "../records/Cls8.h"

#include "../records/ResMgrB9.h"
extern ResMgrB9 g_584ae8;

#include "../records/GameStateB9.h"

#include "../records/MapB9.h"

#include "../records/VmQ.h"

int __cdecl f504f00(int, int);

#include "../records/MapT.h"

#include "../records/CityQ.h"

#include "../records/Elem10.h"

#include "../records/MapQ.h"

#include "../records/ArmyG.h"
#include "../records/GsQ.h"

#include "../records/E7Army.h"

#include "../records/MapM7.h"
#include "../records/C7Q.h"

#include "../records/SpEl.h"
#include "../records/ArmyRd.h"

#pragma once

#pragma pack(push, 1)
#include "../../types/g5pkt.h"
#pragma pack(pop)
#include "../records/G5PktInit.h"
#include "../records/G5PktSink.h"
extern int g_5cd2f0;
extern char *g_5cd2f4;
#include "../records/G5Net.h"
extern G5Net *network_session;
#include "../records/G5Gs.h"
#include "../records/G5Res585408.h"
extern SoundManager g_585408;
#include "../records/G5Pl.h"
#include "../records/G5Army2.h"
#include "../records/G5ArmyM.h"
#include "../../types/g5_records_2.h"
#include "../records/G5EntQ.h"
#include "../records/G5MapMv_2.h"

extern "C" __declspec(dllimport) int __stdcall MessageBeep(unsigned);
extern unsigned g_5834d4;
extern int g_5834d8;
#include "../records/G5Q.h"
#include "../records/G5PkH.h"
#include "../records/G5NetW.h"
#include "../records/G5UiMem.h"
#include "../records/G5Ui.h"
extern int surface_memory_bytes;
#include "../records/G5ResY.h"

#include "../records/G5Reg.h"
extern int g5_reg[4];
extern char g5_s55c340[];
#include "../records/G5ImpP.h"
#include "../records/G5ImpQ.h"
#include "../records/G5ImpO.h"
#include "../records/G5ImpY.h"
struct G5Surf;
#include "../records/G5Win.h"
extern "C" __declspec(dllimport) int __stdcall PtInRect(const G5Rect *r, long x, long y);
extern G5Win *g_583614;
extern "C" __declspec(dllimport) int __stdcall ReleaseCapture(void);
#include "../records/G5Spr.h"

extern lom_iptr g_583610w;
extern int g_5aa128;
#include "../records/G5Surf.h"
extern int g_5a7ac8, g_5a7acc;
#include "../records/G5ObjU.h"
extern G5ObjU g_5d20a0;
extern int g_55c338, g_583618, g_58360c, g_55c334;
extern int g_5a7a38, g_5a7a40, g_5a7a44;
#include "../records/G5Rg2.h"
#include "../records/G5UnitU.h"
extern G5UnitU *g5_unit;
#include "../records/G5Win2.h"

#include "../records/G5E12.h"
#include "../records/G5Arr.h"

#include "../records/G7Rect.h"
struct G7Pipe;
#include "../records/G7Blit.h"
#include "../records/G7Cam.h"
extern G7Blit *g_583730;
#include "../../types/g7_records.h"
#include "../records/G7Imp.h"
#include "../records/G7ImpPool.h"
extern G7ImpPool g_5836f4;
void __cdecl imp_player_free(G7Imp *p);
struct GameScript;
#include "../records/G7Gs.h"
#include "../records/G7Bits.h"
#include "../records/G7Tab.h"
#include "../records/G7Rec_2.h"
void __stdcall g7_4a1c10(lom_iptr a, lom_iptr b, int bit);
#include "../records/G7Rd.h"
int __cdecl lbm_extract_palette(int h, unsigned char *buf, int arg);
#include "../records/G7Arm.h"
extern unsigned g_583740, lightning_draw_start_tick, lightning_draw_max_ms;
unsigned __cdecl f53a110(void);
#include "../records/G7El.h"
#include "../records/G7Cq.h"
#include "../records/G7N920.h"
#include "../records/G7Ey.h"
extern lom_iptr lightning_current;
#include "../records/G7Sl.h"
#include "../records/G7Cr.h"
extern G7Cr lightning_field_table;
extern G7El g_583758;
void __cdecl g7_4a42d0();
void __cdecl lightning_init_field_table();
extern int lightning_field_defs;
extern unsigned char g_5853f0, g_5853f8, g_585400;
extern int pixel_red_shift, pixel_green_shift, pixel_blue_shift;
#include "../records/G7Pb.h"
int __cdecl gfx_load_lbm_palette(const char *name, int arg);
int __cdecl g7_548ed0(unsigned char *a, const void *b, int n);
extern char bmhd_chunk_tag[];
#include "../records/G7Cmd.h"

extern float flt_zero;
int __stdcall g7_4a5390(void *fp);
int __cdecl g7_53a140(void *fp, int off, int whence);
struct G7En;
#include "../records/G7Pf.h"
#include "../records/G7Map.h"
unsigned __cdecl f53a110(void);

#include "../records/G7Tb4.h"
extern double const_neg_half_double;

#include "../records/G7Sub_3.h"
#include "../records/G7Net.h"
extern G7Net g_5cd358;

extern "C" __declspec(dllimport) unsigned long __stdcall GetTempPathA(unsigned long, char *);
int __cdecl f53af20(char *pat, G7Ff *d);
int __cdecl f53b050(int h, G7Ff *d);
void __cdecl f53a790(const char *s);
extern short combat_proc_id;
void __stdcall g7_4a8700(short id);
#include "../records/G7Fs.h"
extern G7Fs g_5876d0;
extern char str_mode_wb[];
extern char str_fopen_rb[];
extern int save_version;
void *__cdecl f539610(char *name, char *mode);
char *__cdecl g7_4a4810();
int __stdcall g7_4a61e0(int a, int b);
void __stdcall g7_4b69a0(int a, int b, int c);
void __cdecl f4afdd0();
void __cdecl g7_4afdc0();
void __cdecl f4afe30();
void __cdecl g7_4afe20();

#include "../records/G7Tri_2.h"
#include "../../types/g7vt.h"
#include "../records/G7Ob2.h"
extern G7Ob2 net_packet_queue;
extern int net_multiplayer_flag;
#include "../records/G7PI.h"
#include "../records/G7T1.h"
#include "../records/G7T2.h"
#include "../records/G7GsA.h"
int __stdcall g7_4b6030(int a);
#include "../records/G7Nm.h"
#include "../../types/g7nb.h"
extern int g_583ad4;
extern int net_file_checksum;
void __stdcall f4b1e60(int *a, int *b, int c);
void __stdcall g7_4b1e40(int a);
void __stdcall net_set_multiplayer_flag(int a);
#include "../records/G7Zz.h"
#include "../records/G7Cmb.h"
#include "../records/G7AE.h"
#include "../records/G7AC.h"
#include "../records/G7Sq.h"
#include "../records/G7GsB.h"
#include "../records/G7Rs.h"
#include "../records/G7Tk.h"
struct G7Nw2;
#include "../records/G7Slots.h"
#include "../records/G7Gs3.h"
struct G7S12 {
    int a0; lom_iptr a4; int a8; lom_iptr ac; int a10; lom_iptr a14; int a18; char lom_gap_0[4]; int  a1c; char lom_gap_1[4]; int  a20; char lom_gap_2[4]; int  a24; int  a28; int  a2c;
    G7S12 *mount_type_ctor();
    G7S12() __asm__("__lom_thisret___ZN5G7S127f4b0a10Ev");
    static void *operator new[](__SIZE_TYPE__ n) { return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
    static void operator delete(void *p) { eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
#include "../records/G7Un.h"
extern G7Un *game_script_vm;
extern unsigned open_wait_net_dialog_proc;
extern int net_open_wait_dialog_proc_value;
extern unsigned g_584438;
extern int net_close_wait_dialog_proc_value;
extern int g_5843e4;
extern unsigned g_5843e8;
extern int net_stat_log_proc_value;
void __cdecl g7_4b69b0();
void __cdecl net_run_close_wait_dialog_proc();
void __cdecl g7_4b4940();
#include "../records/G7E30.h"
#include "../records/G7Gr_2.h"
extern int g_58364c;
#include "../../types/g7gq.h"
#include "../records/G7Sd.h"
#include "../records/G7Fc.h"
#include "../records/G7Tr3b.h"
int __cdecl g7_4b6b30(int i);
int __cdecl g7_4b6b70(int i);
#include "../records/G7Chk.h"
#include "../records/G7Pr.h"

#include "../records/G7Cp.h"
#include "../records/G7Is.h"
extern G7Is imp_table;
#include "../records/G7Rm.h"
#include "../records/G7Lv.h"
struct G7Ifc;

#include "../records/G7Pq.h"
#include "../records/G7Base.h"
#include "../records/G7Cl.h"
#include "../records/G7Ks.h"
struct G7Nw2;
#include "../records/G7Kt.h"
extern unsigned assign_leader_callback;
extern int net_assign_leader_callback_payload;
int __cdecl f4b6b30(int i);
int __cdecl f4b6b70(int i);
#include "../records/G7Tb.h"
extern char g_583ac4;
extern char g_583ac5;
extern char g_583ac6;
extern int net_current_screen;
extern unsigned net_game_select_callback_last_ms;
extern unsigned net_game_select_callback;
extern int net_game_select_proc_value;
int __cdecl g7_4b48e0();
extern char snd_stream_critsec[];
extern void *snd_directsound;
#include "../records/G7Pk_2.h"
extern char str_format_s[];
int __cdecl f53a090(char *buf, const char *fmt, ...);
#include "../records/G7Fp_3.h"
#include "../records/G7A.h"
#include "../records/G7Rm2.h"
extern char g_58674d;
extern int g_5863b8;
extern int ui_hotkeys_enabled;

#include "../records/G7Sx1.h"
#include "../records/G7Sx2.h"
#include "../records/G7Sc.h"
extern char g_58664c[];
#include "../records/G7En.h"
#include "../records/G7Cap.h"
#include "../records/G7Etab.h"

void __stdcall g7_4b6900(char *p, int n);

#include "../records/G7Sl2.h"
int __stdcall g7_4a9e00(int id);
#include "../records/G7Lv2.h"
G7Z1 *__fastcall snd_stream_ctor(G7Z1 *p);

#include "../records/G7Rt.h"
#include "../records/G7M2.h"
extern int net_pending_leave_flags, g_584444, g_584448, g_58444c;
#include "../records/G7Nw2.h"
#include "../records/G7Bb.h"
extern int g_586644;
void __fastcall net_send_typed_chat(G7Pk *p);
#include "../records/G7NiMem_2.h"
#include "../records/G7Ni.h"
extern int g_5cd364, g_5cd368;
extern "C" __declspec(dllimport) void *__stdcall CreateEventA(void *, int, int, const char *);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);

extern int g_586770, g_586778;
#include "../records/G7Lv3.h"
int __stdcall g7_4a9ea0(int a, int b);
void __fastcall snd_find_wav_data_chunk(char *t);

extern "C" int __cdecl strncmp(const char *, const char *, unsigned);
#include "../records/G7UiM.h"
#include "../records/G7UiP.h"
void __fastcall f4b2820(G7Ui4 *p);
#include "../records/G7Cn.h"

extern unsigned scenario_name_proc;
extern int net_scenario_name_proc_value;
extern char net_scenario_path_buffer[];

extern int combat_attacker_player, combat_defender_player;
int __fastcall g7_4b4970(G7Bb *b);
lom_uptr __stdcall g7_4b0b80(unsigned tag, int *pl, int p3);
char *__cdecl net_get_scenario_path();
int __cdecl f548ec0(void *fp);
int __cdecl f548e10(int n);
int __stdcall net_checksum_scenario_file(int *p1, int *p2, int p3);

extern char g_579274[];
G7Sv *__fastcall g7_4b4460(G7Sv *s);
extern int g_584aa0, g_584aa4, g_584ae4, exe_checksum;
void __fastcall net_checksum_init(int *s);
#include "../../types/g7mu.h"
extern int music_pick_toggle;

extern int g_583650;
#include "../../types/g7rc.h"
#include "../records/G7Cv.h"
#include "../records/G7Dst.h"
#include "../records/G7Mm1.h"
#include "../records/G7Mm2.h"
#include "../records/G7Mm3.h"
#include "../records/G7Mm4.h"
extern int g_5838a4;
#include "../records/G7Mp.h"
extern int g_555148;
#include "../records/G7Hm.h"

struct G7ZSc;
#include "../records/G7ZSp.h"
#include "../records/G7Sm.h"
#include "../records/G7ZSl.h"
extern int g_5878e8;
extern int g_55ca60[];
extern int g_5878fc[];
extern int g_587920[];
extern G7Sc g_5a7a14;
extern int g_5a7aa4;
extern G7Rect *g_5a7ab4;

extern char snd_wav_fmt_chunk_tag[], snd_wav_data_chunk_tag[];
extern unsigned short *lightning_palette_colors;
extern short *ui_locked_surface_pixels;
extern int g_585248;
struct G7Ob {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    int f4;
    char lom_gap_0[4]; char p08[0x1c - 8];
    char lom_gap_1[20]; int loc1c;
    char lom_gap_2[4]; char p20[0x44 - 0x20];
    G7Ob() __asm__("__ZN7Holder6C1Ev");
    void f4f5960() __asm__("__ZN5G10Rt16obj_reset_4f5960Ev");
    void f4f5a90(int a) __asm__("__ZN7Q4f5a909fn_4f5a90Ei");
    void f4f5b30(int a) __asm__("__ZN6Holder1fEi$51f95caa");
    void f4f5b90(int a) __asm__("__ZN6Holder1fEi$1037416e");
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
char lom_gap_3[36]; };

#include "../records/G7Mc.h"
extern int g_55cb30[];
struct G7Ds2;

#include "../records/G7Ss.h"
int __cdecl g7_53ac20(void *fp);
#include "../records/G7Vn_2.h"
#include "../records/G7Vn1.h"
#include "../records/G7Vn2.h"
#include "../records/G7Vn3.h"
#include "../records/G7Ow2.h"
#include "../records/G7Ey2.h"
extern G7Ey2 *sigs_session;
#include "../records/G7Y.h"
#include "../records/G7Z.h"

int __cdecl g7_53b220(int *t);
double __cdecl g7_53b200(int t1, int t0);
#include "../records/G7Pal.h"
void __fastcall g7_4b2820(char *p);
