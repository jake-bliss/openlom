#pragma once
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
void __cdecl eng_free(void *p);                  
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

void __fastcall script_trace_helper(GameScript *vm);    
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

extern "C" int strncmp(const char *, const char *, unsigned);
extern "C" char *strncpy(char *, const char *, unsigned);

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

extern "C" void *memset(void *, int, unsigned);
#pragma intrinsic(memset)
extern "C" double sqrt(double);
#pragma intrinsic(sqrt)
#include "../records/K31Map.h"

#include "../records/S12Script.h"
#include "../../types/pal_ent.h"
#include "../records/S12Core.h"
#include "../../types/vec8.h"
#include "../records/S12Tab.h"
#include "../../types/rec8.h"
#include "../records/S12Sub2.h"
#include "../records/S12Pl.h"
#include "../records/S12Tsp.h"
#include "../records/S12City.h"

#include "../../types/rgb6.h"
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

struct G1CNodeA {
    int w[16];
    char lom_gap_0[64]; G1CNodeA *next;
    int idx;
    G1CNodeA() __asm__("__lom_thisret___ZN4G1BT21army_node_ctor_40d2e0Ev");
    ~G1CNodeA() __asm__("__lom_thisret___Z21army_node_dtor_40d300v");
    int f40d4a0(int *fp) __asm__("__ZN12G1CRec40d4a020move_alarm_node_readEPi");
    int f40d3b0(int *fp) __asm__("__ZN8G1BNodeD21move_alarm_node_writeEPi");
    void f40d300() __asm__("__Z21army_node_dtor_40d300v");
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct G1CNodeB {
    int w[16];
    char lom_gap_0[64]; G1CNodeB *next;
    int idx;
    G1CNodeB() __asm__("__lom_thisret___ZN13G1CNode40dcd09tu_40dcd0Ev");
    ~G1CNodeB() __asm__("__lom_thisret___Z9tu_40dcf0v");
    int discover_alarm_node_read(int *fp);
    int discover_alarm_node_write(int *fp);
    void f40dcf0() __asm__("__Z9tu_40dcf0v");
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};

struct G1CListA {
    G1CNodeA *head;
    G1CNodeA *pool;
    int cnt;
    int mode;
    void move_alarm_list_free();
    int move_alarm_list_insert(G1CNodeA *src, int at);
    int move_alarm_list_cancel(int id);
    G1CNodeA *move_alarm_node_alloc();
    void f40d760(G1CNodeA *n) __asm__("__ZN13G1CFree40d7609tu_40d760EP13G1CNode40d760");
    void f40e220();
    int move_alarm_list_load(int *fp);
    int move_alarm_list_save(int *fp);
};
struct G1CListB {
    G1CNodeB *head;
    G1CNodeB *pool;
    int cnt;
    int mode;
    void discover_alarm_list_free();
    int discover_alarm_list_insert(G1CNodeB *src, int at);
    int discover_alarm_list_cancel(int id);
    G1CNodeB *discover_alarm_node_alloc();
    void f40d760(G1CNodeB *n) __asm__("__ZN13G1CFree40d7609tu_40d760EP13G1CNode40d760");
    void f40e220() __asm__("__ZN8G1CListA7f40e220Ev");
    int discover_alarm_list_load(int *fp);
    int discover_alarm_list_save(int *fp);
};

extern int g_578150;
struct G1CNodeC {
    int f00; int  f04; int  f08; int  f0c; int  f10;
    char lom_gap_0[4]; int c14; char lom_gap_1[4]; int  c18;
    char lom_gap_2[4]; int arr[10];
    int cnt;
    int f48;
    lom_iptr f4c;
    G1CNodeC();
    G1CNodeC(const G1CNodeC &o)
    {
        g_578150 += 0x50;
        *this = o;
    }
    ~G1CNodeC() __asm__("__lom_thisret___Z9tu_40eb60v");
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
    void champion_brain_run(GameScript *vm, Entity *e, int p3);
    int champion_brain_read(int *fp);
    int champion_brain_write(int *fp);
    int champion_brain_locate_owner(Entity **out, int *idx);
};
struct G1CGS : GameState {
    Entity *f44c0c0(int, int *) __asm__("__lom_abi_b4127da079");
    int f41d2f0(Entity *, int) __asm__("__ZN2CT14army_set_ownerEP5ArmyAi");
    void f424580(int *id);
};
struct G1CMapX : Map {
    int f4a7d50(Entity *e, int loc) __asm__("__ZN3Map13insert_entityEP6Entityi");
    int f4a6f60(int from, unsigned mask) __asm__("__ZN7M4a6f6020map_nearest_free_locEii");
};
struct G1CRecB : Rec400 {
    void f52bb10(int a, int b) __asm__("__ZN4D2Bw7bt_swapEii");
};
struct G1CListC {
    G1CNodeC *head;
    G1CNodeC *pool;
    int mode;
    void champion_brain_list_free();
    G1CNodeC *champion_brain_list_find(int id);
    void champion_brain_recycle(G1CNodeC *n);
    void champion_brain_list_clear();
    G1CNodeC *champion_brain_alloc();
    int champion_brain_list_remove(int id);
    int champion_brain_list_set(G1CNodeC *src);
    int f40f1c0(ArmyA *a, unsigned mask, int unused, int key);
    void champion_brain_list_enum_matching(Entity *ent, unsigned tag, lom_svpay payload, int unused, int key);
    void f40f460(GameScript *vm);
    int champion_brain_list_load(int *fp);
    int champion_brain_list_save(int *fp);
};
struct __attribute__((aligned(8))) G1CSlotL {
    int w[19];
    ~G1CSlotL() __asm__("__lom_thisret___ZN5G12St7f526e90Ev");
char lom_gap_0[44]; };
struct G1CArmyC : ArmyA {
    G1CNodeC *army_find_champion_with_brain(int *out);
    int army_swap_units(int a, int b);
    int f413180(int loc) __asm__("__ZN5ArmyH21army_nearest_free_locEi");
    void army_unit_military_units_remaining(int i);
    int army_exit_site();
    int f414e50(unsigned m, int *out) __asm__("__ZN5ArmyT16army_split_unitsEjPi");
    void army_teleport(int a);
    int f4225a0(Entity *e, int k) __asm__("__ZN2Ar15army_enter_siteEPS_i");
    int army_teleport_units(unsigned m, int a);
    int army_split_units_to_player(unsigned m, int a);
    void army_restore_health(int n, unsigned mask);
    int army_turns_to_destination();
    int army_unit_count_castable_spells(int i);
    int f426b40(char *rec);
    int f4192c0() __asm__("__ZN5ArmyH22army_min_movement_leftEv");
    int f507200() __asm__("__ZN5G11Ja23army_slot_min_e8_507200Ev");
    struct G1CObjF *map_get() __asm__("__ZN4G9Ct7map_getEv");
    int f4c2a10(int x) __asm__("__ZN5G8Ent7f4c2a10Ei");
    int army_unit_current_combat_attack_spell(int i);
    int army_unit_current_combat_defend_spell(int i);
    int army_unit_current_terra_spell(int i);
    int army_unit_current_general_spell(int i);
    void army_unit_enum_combat_attack_spells(void *a, unsigned b, int *c, int i);
    void army_unit_enum_combat_defend_spells(void *a, unsigned b, int *c, int i);
    void army_unit_enum_terra_spells(void *a, unsigned b, int *c, int i);
    void army_unit_enum_general_spells(void *a, unsigned b, int *c, int i);
};
struct G1CSlotP {
    int w[19];
    int f529480(Player *) __asm__("__ZN5G12Sl7f529480EPv");
    int f529520(Player *) __asm__("__ZN5G12Sl7f529520EPv");
    int f529600(Player *) __asm__("__ZN5G12Sl7f529600EPv");
    int f5296a0(Player *) __asm__("__ZN5G12Sl7f5296a0EPv");
    void f529780(Player *, void *, unsigned, int *) __asm__("__ZN5G12Sl7f529780EPvP5G1AVmjPi");
    void f529830(Player *, void *, unsigned, int *) __asm__("__ZN5G12Sl7f529830EPvP5G1AVmjPi");
    void f529910(Player *, void *, unsigned, int *) __asm__("__ZN5G12Sl7f529910EPvP5G1AVmjPi");
    void f5299b0(Player *, void *, unsigned, int *) __asm__("__ZN5G12Sl7f5299b0EPvP5G1AVmjPi");
};
struct G1CSlotQ {
    int w[19];
    void f522000(int *a, int *b) __asm__("__ZN5G11Sq27unit_get_hit_points_and_maxEPiS0_");
    int f528320(int k) __asm__("__ZN4D2Sy13sl_distributeEi");
};
struct G1CObjF {
    int f531fb0(int a, void * b) __asm__("__ZN4D2Bo9best_slotEjPc");
};
struct G1CObjG {
    int path_pool_next_step(int *p, int z) __asm__("__ZN7G1CRuns19path_pool_next_stepEPii");
};
extern G1CObjG path_step_pool;
struct G1CTabH {
    Entity *f4fbed0(void * prev) __asm__("__ZN5G10Ls22entity_table_next_armyEP5G10Fe");
};
extern G1CTabH map_entity_table;
struct G1CSlotR {
    int w[19];
    char *f521e00() __asm__("__ZN5G11Id20unit_type_get_recordEv");
    int f525fc0() __asm__("__ZN5G12Sl7f525fc0Ev");
    int f4287c0(int k) __asm__("__ZN5G1DS419art_has_type_4287c0Ei");
};
struct __attribute__((aligned(8))) G1CTabI {
    int cnt;
    char *f4efe80(int i) __asm__("__ZN1T12cls4_get_recEi");
};
extern G1CTabI spell_table;
struct G1CPlrS {
    int f4beef0(int k) __asm__("__ZN4G8Bs7f4beef0Ei");
};

struct G1CRunRec {
    char p[0xc];
    int n;
    char q[0x24 - 0x10];
    unsigned char bytes[1];
};
struct G1CRuns {
    unsigned char *p;
    int size;
    ~G1CRuns();
    void path_pool_free();
    int path_pool_alloc(int n);
    int path_pool_find_free_run(int n);
    int path_pool_store(G1CRunRec *r);
    int path_pool_next_step(int *pos, int clear);
    int path_pool_release_path(int *pos);
};
extern char g_555d54[];
struct __attribute__((aligned(8))) G1CSlotS {
    int w[19];
    int f52b110() __asm__("__ZN5G12Sl7f52b110Ev");
    int f52b210() __asm__("__ZN5G12Sl7f52b210Ev");
    int unit_permanent_polymorph(int def) __asm__("__ZN5G12Sl24unit_permanent_polymorphEi");
    struct G1CLinkT *f529140() __asm__("__ZN5G12Sl7f529140Ev");
char lom_gap_0[44]; };
struct __attribute__((aligned(8))) G1CLinkT {
    int w[4];
    char lom_gap_0[16]; int f10;
};
struct __attribute__((aligned(8))) G1CDefT {
    char p[0x1c];
    char lom_gap_0[28]; int f1c;
    char lom_gap_1[4]; char q[0x164 - 0x20];
    char lom_gap_2[68]; int f164;
    char r[1000 - 0x168];
};
extern int g_5cd2f0;
extern G1CDefT *g_5cd2f4;
struct G1CArmyS : ArmyA {
    int army_unit_has_special_effect(int i);
    int army_unit_can_transfer_artifacts(int i);
    int f427440(int def);
};
struct G1CPktInit0 { void f48cc40() __asm__("__ZN6G5PktC11packet_initEv"); };
struct GameScript;
 
struct G1CVal { unsigned tag; lom_iptr v; };
struct G1CRec80 {
    int f0; char lom_gap_0[4]; int  f4; char lom_gap_1[4]; int  f8; int  fc; int  f10; int  f14; int  f18; int  f1c; int  f20;
    G1CVal vals[11];
    int f7c;
    G1CRec80();
    ~G1CRec80() __asm__("__lom_thisret___Z18misc_sub_80_42d430v");
    int art_type_current_value();
    static void *operator new[](__SIZE_TYPE__ n) { return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) { ENG_FREE(p); }
};
extern int art_type_memory_bytes;
struct G1CVmLink { void f4d61b0(void *p) __asm__("__ZN9PairTable4initEPK9PairEntry"); };
extern char art_type_field_table[], g_5788d0[], art_node_field_table[], g_578980[];
struct G1CArtTab {
    int cnt, cap;
    G1CRec80 *arr;
    ~G1CArtTab();
    int art_type_table_alloc(int n);
    int art_type_table_add(G1CRec80 *src);
    void art_type_table_enum(GameScript *vm, unsigned tag, lom_svpay payload);
    void art_type_table_free();
};
extern char g_5cd340[];
struct G1CNodeT { char p[0x14]; G1CNodeT *next; G1CNodeT(); };
extern G1CNodeT *g_578818;
extern int g_5788c8;
extern unsigned char g_578800;
