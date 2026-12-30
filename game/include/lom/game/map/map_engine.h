#pragma once
#include "../../types/sound_manager.h"
#include "../core/script_values.h"
 
#pragma once

#include "../records/EntityClass.h"

struct Entity;
struct Map;
struct GameState;

#include "../../types/entity.h"

#include "../records/PathMark.h"

#include "../../types/aux_base.h"

struct ArmyUnit;
struct BldgUnit;
#include "../../types/entity_table.h"

#include "../../types/cell.h"

#include "../../types/loc.h"

#include "../records/TileDefs.h"

#include "../../types/map.h"

#include "../../types/res_mgr.h"

#include "../records/LocObs_2.h"
#include "../records/MapGuard.h"

#include "../records/Rec1k.h"

#include "../../types/player.h"

#include "../../types/game_state.h"

extern GameState g_state;                        
extern Entity g_bldg_neutral;                 
extern char g_move_cs[];                         
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern char eng_dbg_file[];                      
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");     
void *__stdcall eng_dbg_alloc(int, const char *, int, int) __asm__("_lom_storm_SMemAlloc");
int __cdecl eng_fwrite(const void *p, int size, int n, void *fp) __asm__("_lom_crt_fwrite");    
int __cdecl eng_fread(void *p, int size, int n, void *fp) __asm__("_lom_crt_fread");           
void __cdecl eng_free(void *p) __asm__("_fclose");                  
void __cdecl eng_qsort(void *base, int n, int size, int (__cdecl *cmp)(const void *, const void *));    
int __cdecl entity_cmp_a(const void *a, const void *b);    
int __cdecl entity_cmp_b(const void *a, const void *b);    
extern unsigned char g_sort_mode;                
extern int g_sort_flag;                          
extern int g_total_bytes;                        
extern MapGuard g_map_guard;                     
extern ResMgr g_res;                             
extern LocObs g_locobs;                          
                             
extern int next_artifact_id;                             
extern Rec1k g_rec_5a8078[];                     
extern int next_object_uid;                             
extern int g_5d3344;                             
#define ENG_FREE(p) do { if ((p) != 0) eng_dbg_free((p), eng_dbg_file, 0x3f6, 0); } while (0)

#include "../../types/unit_slot.h"

#define EF(T, o) (*(T *)((char *)this + (o)))

#define PF(p, T, o) (*(T *)((char *)(p) + LOM_PFOFF(p, T, o)))

#include "../../types/spr_obj.h"

#include "../records/Holder6.h"

#include "../records/SlotM6.h"

#include "../records/MemA.h"

#include "../../types/army.h"

#include "../records/BldgC.h"

#include "../../types/rec5c.h"

#include "../records/Cls9.h"

#include "../records/Cls7.h"

#include "../../types/script_arg.h"

#include "../records/Cls4.h"

#include "../../types/city_slot.h"

#include "../records/City.h"

extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);

#include "../records/Map6.h"

#include "../records/GS6.h"

extern int g_5d2d60;
#include "../records/Elem0c.h"
#include "../records/Cls50.h"

#pragma once

#define LOM_GS_REPORT_SYM __asm__("__ZN4E3Gs27script_report_current_errorEv")
#define LOM_GS_PUSH_VALUE_SYM __asm__("__ZN10GameScript4pushEj9lom_svpay")
#define LOM_GS_EXEC_VALUE_SYM __asm__("__ZN10GameScript13exec_value_svE11ScriptValue")
#include "../../types/script.h"

typedef void (__cdecl *ScriptOp)(GameScript *vm);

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
        *oi =  LOM_VIEW_map_map_engine_778 ;
        *of = *oi << 8;
        *ff = (float)*oi;
        return 1;
    case 2:
        *of =  LOM_VIEW_map_map_engine_783 ;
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
        *oi =  LOM_VIEW_map_map_engine_820 ;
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

void __fastcall script_trace_helper(GameScript *vm);    
static inline int vm_conv_int(const ScriptValue &v, int *o)
{
    switch (v.tag & 0xff) {
    case 1: *o =  LOM_VIEW_map_map_engine_870 ; return 1;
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
        LOM_VIEW_map_map_engine_905 ;
        LOM_VIEW_map_map_engine_906 ;
        return;
    }
    vm->throw_error(3);
}

void *__stdcall script_dbg_alloc(int size, const char *file, int line, int z);   
void __stdcall script_dbg_free(void *p, const char *file, int line, int z);      

static inline int vmc_dec_int(const ScriptValue *p, int *oi)
{
    switch (p->tag & 0xff) {
    case 1: *oi =  LOM_VIEW_map_map_engine_941 ; return 1;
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

extern "C" int strncmp(const char *, const char *, unsigned) __asm__("_lom_crt_strncmp");
extern "C" char *strncpy(char *, const char *, unsigned) __asm__("_lom_crt_strncpy");

extern GameScript *g_sort_vm;       

extern "C" void qsort(void *, __SIZE_TYPE__, __SIZE_TYPE__, int (__cdecl *)(const void *, const void *));
extern int __fastcall vmc_41da00(GameScript *vm);

typedef void (__cdecl *ScriptNativeFn)(GameScript *vm);

#include "../records/FieldTable.h"
int __stdcall script_field_push(GameScript *vm, int offset, int type, void *base);    
int __stdcall script_field_pop(GameScript *vm, int offset, int type, void *base);     

int __cdecl fetch_unit(GameScript *vm, EngUnit **out);           
int __cdecl fetch_unit2(GameScript *vm, EngUnit **out, int *idx);    
int __cdecl fetch_kind7(GameScript *vm, EngKind7 **out);         
int __cdecl fetch_kind3(GameScript *vm, EngKind3 **out);         
int __cdecl fetch_dialog(GameScript *vm, EngDialog **out);       
int __cdecl fetch_498040(GameScript *vm, EngObj498040 **out);    
int __cdecl fetch_player(GameScript *vm, EngPlayer **out);       
int __cdecl fetch_sprite(GameScript *vm, EngSprite **out);       

#include "../records/EngRegistry.h"
extern EngRegistry g_registry;                            

#include "../records/DialogReg.h"                 
extern DialogReg g_dialog_reg;                                          
#include "../records/Reg5a7b50.h"              
extern Reg5a7b50 g_reg_5a7b50;                                          

int __fastcall script_set_path_660(GameScript *vm, int edx_unused, const char *s);    
int __fastcall script_set_path_55c(GameScript *vm, int edx_unused, const char *s);    
int __fastcall script_set_path_764(GameScript *vm, int edx_unused, const char *s);    
void __fastcall script_set_field_88(GameScript *vm, int edx_unused, int v);           

int __cdecl c3_fwrite(const void *p, int size, int n, void *fp);    
int __cdecl c3_fread(void *p, int size, int n, void *fp);           
int __fastcall script_name_to_buf(GameScript *vm, int edx_unused, unsigned tag, int payload, void *fp);    
int __fastcall script_name_from_buf(GameScript *vm, int edx_unused, ScriptValue *out, void *fp);    
int __cdecl c3_sprintf(char *buf, const char *fmt, ...);     
char * __fastcall c3_val_text(GameScript *vm, int edx_unused, unsigned tag, lom_svpay payload, int z);    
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

extern GameScript *g_vm_5a7b78;  

#include "../records/HelpPanels.h"
extern HelpPanels g_5aa1f0;
#include "../records/QuestLog.h"
extern QuestLog quest_log;

extern "C" void *memset(void *, int, unsigned) __asm__("_lom_crt_memset");
#pragma intrinsic(memset)
extern "C" double sqrt(double);
#pragma intrinsic(sqrt)
#include "../records/K31Map.h"

#include "../records/S12Script.h"
#include "../../types/pal_ent.h"
#include "../records/S12Core_2.h"
#include "../../types/vec8.h"
#include "../records/S12Tab.h"
#include "../../types/rec8.h"
#include "../records/S12Sub2.h"
#include "../records/S12Pl.h"
#include "../records/S12Tsp.h"
#include "../records/S12City.h"

#include "../../types/rgb6.h"
#include "../records/LoB_2.h"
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

#include "../../types/player43c.h"
#include "../records/GameStateB9.h"

Entity *__cdecl f47cbd0();

#include "../records/TableB9.h"
extern char combat_attacker_unit_outcomes[0xb4];
extern char combat_defender_unit_outcomes[0xb4];

#include "../records/MapB9.h"
#include "../records/SlotQ.h"
#include "../records/VmQ.h"
extern int generic_event_proc;
extern int g_5a7d88;
extern int g_5aa18c;
int __cdecl f504f00(int, int);
#include "../records/BldB9.h"
extern int political_attitude_change_proc;
extern int political_attitude_change_proc_value;
#include "../records/OwnQ.h"
#include "../records/EntR.h"
#include "../records/TdB9.h"
extern "C" __declspec(dllimport) void __stdcall h54d0f8(const char *);
int __cdecl h53a110(void);
extern int g_55c9a0[];
extern int g_55c9c0[];
extern char g_55cb54[];
extern float g_54da84;
#include "../records/MapT.h"
#include "../records/EntQ.h"
extern int g_557310[3];
#include "../records/CityQ.h"
#include "../../types/bldg_rec17.h"
#include "../records/BldSite.h"
#include "../records/BldE_2.h"
#include "../records/Elem10.h"
#include "../records/TdAlloc.h"
#include "../../types/building_out.h"
extern unsigned unit_cost_proc;
extern int unit_cost_proc_payload;
int __cdecl unit_get_build_cost(int a, int b, EntId *e, Out5 *o);

#include "../../types/bldg_req.h"
#include "../records/MapQ.h"
#include "../records/PlQ.h"
#include "../records/EntC.h"
#include "../records/ArmyQ.h"
#include "../records/ArmyG.h"
#include "../records/GsQ.h"

#include "../records/S7Obj.h"
#include "../records/H7Obj.h"
#include "../records/P7Obj.h"
#include "../records/Q7Obj_2.h"
#include "../records/E7Army.h"
#include "../records/Rec7.h"
#include "../records/MapM7.h"
#include "../records/C7Q.h"
extern int net_tick;
extern int g_55b0d0[];
extern int g_55b0f0[];

#include "../../types/ent_slot10.h"
extern char g_5787c8;
extern int g_5787cc;

#include "../records/SpEl.h"
#include "../records/ArmyRd.h"

#include "../../types/obj_slot16.h"
extern unsigned map_terrain_sprite_delta_proc;
extern int tsprite_delta_proc_data;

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
struct G7Rd {
    lom_iptr h;
    char p04[4];
    unsigned char *buf;
    char p0c[8];
    G7Rd(const char *name, int a, int b, int c, int d) __asm__("__lom_thisret___ZN4E3Rd16file_read_4fe720EPKcjPcii");
    ~G7Rd() __asm__("__lom_thisret___ZN5G10Fi14free_if_4fe9c0Ev");
};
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

extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);

struct G7Sub {
    void f4f6c60(void *fp) __asm__("__ZN4Self21sprites_save_map_partEPv");
    void f4f73e0(void *fp, int clr) __asm__("__ZN7TableB96load_cEPvi");
    void f4f7c50(void *fp);
    void f4f9c00(void *fp);
};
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
void __cdecl f4afdd0() __asm__("__Z17cls9_clear_5839f0v");
void __cdecl g7_4afdc0();
void __cdecl f4afe30() __asm__("__Z12cls9_fp_initv");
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
struct G7Nm {
    void snd_play_file_on_slot(const char *s, int a) __asm__("__ZN4G7Pq21snd_play_file_on_slotEPci");
};
#include "../../types/g7nb.h"
extern int g_583ad4;
extern int net_file_checksum;
void __stdcall f4b1e60(int *a, int *b, int c) __asm__("__Z26net_checksum_scenario_filePiS_i");
void __stdcall g7_4b1e40(int a);
void __stdcall net_set_multiplayer_flag(int a);
#include "../records/G7Zz.h"
#include "../records/G7Cmb.h"
#include "../records/G7AE.h"
#include "../records/G7AC.h"
#include "../records/G7Sq.h"

struct G7GsB : GameState {
    void f483cf0() __asm__("__ZN5G5GsL23net_xfer_timeout_483cf0Ev");
    void f483cd0() __asm__("__ZN5G5GsK21net_xfer_clear_483cd0Ev");
    int net_send_options_packet();
    int f483c50(int i) __asm__("__ZN5G5GsI22net_player_stat_483c50Ei");
    void net_post_assign_leader_packet(int a, int b) __asm__("__ZN4G8Gs29net_post_assign_leader_packetEii");
    int f4b7b10(int a, int b) __asm__("__lom_abi_74d9743384");
    int f483010(char *name, void *rec, char *tail) __asm__("__ZN10E2Gs48301026save_file_read_header_onlyEPKcPcS2_");
    void player_send_set_name(int i, char *p) __asm__("__lom_abi_f9c4fd2274");
};
#include "../records/G7Rs.h"

#include "../records/G7Tk.h"
struct G7Nw2;
#include "../records/G7Slots.h"
#include "../records/G7Gs3.h"
#include "../records/G7S12.h"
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
struct G7Lv {
    char *net_option_at(char idx);
    char *net_option_at(int idx) __asm__("__ZN4G7Lv13net_option_atEc");
    int net_options_turn_time_limit_ms();
    void net_option_set_value(char a, char b, int c);
    void net_option_set_min(int idx, char v, int notify);
    void net_option_set_max(int idx, char v, int notify);
    void net_set_scenario_name(char *name);
};
struct G7Ifc;

#include "../records/G7Pq.h"
struct __attribute__((aligned(8))) G7Base {
    char p[0x3f0];
    G7Base() __asm__("__ZN4G7CnC2Ev");
    ~G7Base() __asm__("__ZN4G7CnD2Ev");
char lom_gap_0[580]; };
struct G7Sub3 {
    G7Sub3() __asm__("__lom_thisret___ZN4G7T27f4b1bb0Ev");
    ~G7Sub3() __asm__("__lom_thisret___Z7op_noopP10GameScript");
};
#include "../records/G7Cl.h"
struct G7Ks {
    int f4b4630(int key);
    int f4b6030(int i) __asm__("__lom_abi_c8a3ee830c");
};
struct G7Nw2;
#include "../records/G7Kt.h"
extern unsigned assign_leader_callback;
extern int net_assign_leader_callback_payload;
int __cdecl f4b6b30(int i) __asm__("__Z9g7_4b6b30i");
int __cdecl f4b6b70(int i) __asm__("__Z9g7_4b6b70i");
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
struct G7Fp {
    int p0;
    void *fp;
    void f4b3c50();
    void f4b3990() __asm__("__Z23snd_find_wav_data_chunkPc");
};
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
struct G7NiMem {
    G7NiMem() __asm__("__lom_thisret___ZN4G9Cq7f4c4e20Ev");
    ~G7NiMem() __asm__("__lom_thisret___ZN4G9Cq7f4c4e40Ev");
};
#include "../records/G7Ni.h"
extern int g_5cd364, g_5cd368;
extern "C" __declspec(dllimport) void *__stdcall CreateEventA(void *, int, int, const char *);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern int g_586770, g_586778;
#include "../records/G7Lv3.h"
int __stdcall g7_4a9ea0(int a, int b);
void __fastcall snd_find_wav_data_chunk(char *t);

extern "C" int __cdecl strncmp(const char *, const char *, unsigned);
#include "../records/G7UiM.h"
#include "../records/G7UiP.h"
void __fastcall f4b2820(G7Ui4 *p) __asm__("__Z9g7_4b2820Pc");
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
struct __attribute__((aligned(8))) G7Mm1 { char b[0x2c]; G7Mm1() __asm__("__ZN1TC1Ev"); ~G7Mm1() __asm__("__lom_thisret___ZN5G10T116jmp_thunk_4f5d10Ev"); char lom_gap_0[44]; };
struct __attribute__((aligned(8))) G7Mm2 { char b[0x15c]; G7Mm2() __asm__("__lom_thisret___ZN6G11Rs215res_init_508ab0Ev"); ~G7Mm2() __asm__("__lom_thisret___ZN6G11Rs324res_release_thunk_508af0Ev"); char lom_gap_0[52]; };
struct __attribute__((aligned(8))) G7Mm3 { char b[0x54]; G7Mm3() __asm__("__ZN4G6SaC1Ev"); ~G7Mm3() __asm__("__ZN4G6SaD1Ev"); char lom_gap_0[84]; };
struct __attribute__((aligned(8))) G7Mm4 { char b[0x20]; G7Mm4() __asm__("__lom_thisret___ZN5G12Z97f531a60Ev"); ~G7Mm4() __asm__("__lom_thisret___ZN5E4Th312thunk_531a70Ev"); char lom_gap_0[32]; };
extern int g_5838a4;
struct __attribute__((aligned(8))) G7Mp {
    char f0; char  p1[3];
    char lom_gap_0[4]; int f4; int  f8; int  fc; int  f10; int  f14; char lom_gap_1[4]; int  f18;
    G7Mm1 m1;
    int f48; char lom_gap_2[4]; int  f4c; char lom_gap_3[4]; int  f50; char lom_gap_4[4]; int  f54; char lom_gap_5[4]; int  f58; char lom_gap_6[4]; int  f5c; char lom_gap_7[4]; int  f60; char lom_gap_8[4]; int  f64; char lom_gap_9[4]; int  f68; int  f6c; int  f70;
    char lom_gap_10[4]; char p74[0xa8 - 0x74];
    char lom_gap_11[4]; void *fa8; int *fac;
    char pb0[0xb8 - 0xb0];
    int fb8; int  fbc;
    char pc0[0xd8 - 0xc0];
    char lom_gap_14[8]; G7Mm2 m2;
    G7UiM u1;
    G7UiM u2;
    int f274;
    G7Mm3 m3;
    int f2cc; char lom_gap_15[4]; int  f2d0; char lom_gap_16[4]; int  f2d4; char lom_gap_17[4]; int  f2d8; char lom_gap_18[4]; int  f2dc; char lom_gap_19[4]; int  f2e0; int  f2e4;
    G7Mm4 m4;
    G7Mp();
    ~G7Mp();
    void map_path_init() __asm__("__ZN4G7Zz13map_path_initEv");
    void map_path_free() __asm__("__ZN4G7Zz13map_path_freeEv");
    void f4a4b00(int a) __asm__("__ZN3Map11free_arraysEi");
};
extern int g_555148;
#include "../records/G7Hm.h"
extern "C" char *strncpy(char *, const char *, unsigned);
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
#include "../records/G7Ob.h"

#include "../records/G7Mc.h"
extern int g_55cb30[];
struct G7Ds2;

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
