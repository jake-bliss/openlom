#pragma once
#include "../../types/sound_manager.h"
#include "../core/script_values.h"
 
#pragma once
 
#pragma once
 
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

#define LOM_MAP_LOC_X LOM_VIEW_net_turn_sync_137
#define LOM_MAP_LOC_Y LOM_VIEW_net_turn_sync_138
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
int __cdecl eng_fwrite(const void *p, int size, int n, void *fp);    
int __cdecl eng_fread(void *p, int size, int n, void *fp);           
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

struct Holder6 {
    int f4;
    char lom_gap_0[4]; char p08[0x1c - 8];
    char lom_gap_1[20]; int loc1c;
    char lom_gap_2[4]; char p20[0x2c - 0x20];
    char lom_gap_3[12]; Obj6 *spr;
    Holder6();
    int rd(void *fp);
    ~Holder6(); virtual void scalar_dtor_slot(unsigned);
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    static void *operator new(__SIZE_TYPE__ n) { LOM_VIEW_net_turn_sync_310 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) {  LOM_VIEW_net_turn_sync_311 eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};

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
struct __attribute__((aligned(8))) Elem0c {
    char b[0xc];
    ~Elem0c();
    static void operator delete[](void *p)
    { LOM_VIEW_net_turn_sync_482
        if (p)
            eng_dbg_free(p, eng_dbg_file, 0x3f6, 0);
    }
};
#include "../records/Cls50.h"

#pragma once

#define LOM_GS_THROW_VIEW LOM_VIEW_net_turn_sync_628
#define LOM_GS_POP_VIEW LOM_VIEW_net_turn_sync_636
#include "../../types/script.h"

typedef void (__cdecl *ScriptOp)(GameScript *vm);

inline void vm_push_valarg(GameScript *vm, ScriptValue v)
{ LOM_VIEW_net_turn_sync_745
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
{ LOM_VIEW_net_turn_sync_756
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
{ LOM_VIEW_net_turn_sync_770
    switch (v.tag & 0xff) {
    case 1: *out = v.i; return 1;
    case 2: *out = v.i * (1.0 / 256.0); return 1;
    case 4: *out = v.f; return 1;
    }
    return 0;
}
static inline int vm_decode_all3(const ScriptValue *p, int *oi, int *of, float *ff)
{ LOM_VIEW_net_turn_sync_779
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
{ LOM_VIEW_net_turn_sync_800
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
{ LOM_VIEW_net_turn_sync_821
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
{ LOM_VIEW_net_turn_sync_872
    switch (v.tag & 0xff) {
    case 1: *o = lom_cld(8, &(v.i)); return 1;
    case 2: *o = v.i >> 8; return 1;
    case 4: *o = (int)v.f; return 1;
    }
    return 0;
}

static inline void vm_push_tp(GameScript *vm, unsigned t, int p)
{ LOM_VIEW_net_turn_sync_904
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
{ LOM_VIEW_net_turn_sync_943
    switch (p->tag & 0xff) {
    case 1: *oi = lom_cld(8, &(p->i)); return 1;
    case 2: *oi = p->i >> 8; return 1;
    case 4: *oi = (int)p->f; return 1;
    }
    return 0;
}
static inline int vmc_dec_int_v(ScriptValue p, int *oi)
{ LOM_VIEW_net_turn_sync_952
    switch (p.tag & 0xff) {
    case 1: *oi = p.i; return 1;
    case 2: *oi = p.i >> 8; return 1;
    case 4: *oi = (int)p.f; return 1;
    }
    return 0;
}
static inline int vmc_decode_v(ScriptValue p, int *a, int *b, float *c)
{ LOM_VIEW_net_turn_sync_961
    return script_value_decode(&p, a, b, c);
}
static inline int vmc_dec_int_tp(unsigned tag, int payload, int *oi)
{ LOM_VIEW_net_turn_sync_965
    switch (tag & 0xff) {
    case 1: *oi = payload; return 1;
    case 2: *oi = payload >> 8; return 1;
    case 4: *oi = (int)*(float *)&payload; return 1;
    }
    return 0;
}
static inline ScriptDictEntry *vmc_find(GameScript *vm, ScriptDict *d, unsigned tag, int key)
{ LOM_VIEW_net_turn_sync_974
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
{ LOM_VIEW_net_turn_sync_1152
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
{ LOM_VIEW_net_turn_sync_1186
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
struct LoB {
    R6 *arr;
    char p04[8];
    int n;
    char lom_gap_0[4]; char p10[0x1b8 - 0x10];
    char lom_gap_1[24]; int ready;
    void region_map_label_connectivity();
    int eqb(int x, int y) {  LOM_VIEW_net_turn_sync_1423 short v = arr[x].b; return v == arr[y].b; }
    int eqc(int x, int y) {  LOM_VIEW_net_turn_sync_1424 short v = arr[x].c; return v == arr[y].c; }
};
extern LoB region_map;
 
inline int same_region(unsigned f, int la, int le)
{ LOM_VIEW_net_turn_sync_1429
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
struct Elem10 {
    int a, b, c, d;
    Elem10();
    ~Elem10();
    static void *operator new[](__SIZE_TYPE__ n) { LOM_VIEW_net_turn_sync_1560 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) {  LOM_VIEW_net_turn_sync_1561 eng_dbg_free(p, eng_dbg_file, 0x3fa, 0); }
};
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

struct SpEl {
    int a, b;
    ArmyC *c;
    SpEl();
    ~SpEl();
    static void *operator new[](__SIZE_TYPE__ n) { LOM_VIEW_net_turn_sync_1677 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) {  LOM_VIEW_net_turn_sync_1678 eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
};
#include "../records/ArmyRd.h"

#include "../../types/obj_slot16.h"
extern unsigned map_terrain_sprite_delta_proc;
extern int tsprite_delta_proc_data;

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

struct __attribute__((aligned(8))) G5E12 {
    int a; char lom_gap_0[4]; int  b; char lom_gap_1[4]; int  c;
    G5E12();
    ~G5E12();
    static void *operator new[](__SIZE_TYPE__ n) { LOM_VIEW_net_turn_sync_1856 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) {  LOM_VIEW_net_turn_sync_1857 eng_dbg_free(p, eng_dbg_file, 0x3fa, 0); }
};
#include "../records/G5Arr.h"

#include "../records/G6W44.h"
#include "../../types/g6_records.h"
#include "../records/G6UnitU.h"
#include "../records/G6ImpQ.h"
extern int g_583658;
extern int g_583654, g_58364c, g_583650, g_58365c, g_5789b8, g_58362c;
#include "../records/G6Pay.h"
#define G6D(n) virtual int __stdcall d##n();
#include "../records/G6Dds.h"
int __cdecl ddraw_check_result(int, const char *);
#include "../records/G6Rm.h"

struct G6Pl {
    lom_iptr a0; int w; char lom_gap_0[4]; int  h; char lom_gap_1[4]; int  pitch; lom_iptr x10; int flags;
    G6Dds *z18;
    char *z1c;
    void surface_clear_fields();
    int surface_set_sub_rect(G6Pl *src, int *rect);
    void f496880(void *q, int a, int b, int c, int d);
    void f496340(void *q, int a, int b, int c);
    void f495640(void *q, int a, int b, int c, int d, int e, int f);
    int surface_allocate(int a, int b, int c);
    void surface_free();
    void surface_unlock();
    int surface_lock(G6Dds *s, lom_iptr tag);
    void f495370(lom_iptr a);
    G6Pl(G6Dds *s);
    G6Pl(int w, int h);
    G6Pl(G6Dds *s, G6O2 *o, G6O3 *c);
    G6Pl() {  LOM_VIEW_net_turn_sync_1933 surface_memory_bytes += 0x20; surface_clear_fields(); }
    ~G6Pl() {  LOM_VIEW_net_turn_sync_1934 surface_memory_bytes -= 0x20; surface_free(); }
    static void *operator new(__SIZE_TYPE__ n) { LOM_VIEW_net_turn_sync_1935 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *q) {  LOM_VIEW_net_turn_sync_1936 eng_dbg_free(q, eng_dbg_file, 0x3eb, 0); }
};
struct G6Pl2 {
    lom_iptr a0;
    char b[0x1c]; LOM_PAD(20);
    void surface_clear_fields();
    void f495370(lom_iptr a);
    G6Pl2(lom_iptr x);
    static void *operator new(__SIZE_TYPE__ n) { LOM_VIEW_net_turn_sync_1944 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *q) {  LOM_VIEW_net_turn_sync_1945 eng_dbg_free(q, eng_dbg_file, 0x3eb, 0); }
char lom_gap_0[28]; };
struct __attribute__((aligned(8))) G6Pl9 {
    char b[0x158];
    G6Pl9(int x);
    static void *operator new(__SIZE_TYPE__ n) { LOM_VIEW_net_turn_sync_1950 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *q) {  LOM_VIEW_net_turn_sync_1951 eng_dbg_free(q, eng_dbg_file, 0x3eb, 0); }
char lom_gap_0[72]; };
#include "../records/G6El.h"
#include "../records/G6Q.h"
extern int g_58341c, g_584728;
struct G6Pl4 {
    G6Pl *a;
    int b, c, d, e;
    int doodad_is_valid();
    void doodad_clamp_rect();
    G6Pl4(G6Pl *a_, int b_, int c_, int d_, int e_) {  LOM_VIEW_net_turn_sync_1970 g_58364c += 0x14; a = a_; b = b_; c = c_; d = d_; e = e_; }
    ~G6Pl4() {  LOM_VIEW_net_turn_sync_1971 g_58364c -= 0x14; }
    static void *operator new(__SIZE_TYPE__ n) { LOM_VIEW_net_turn_sync_1972 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *q) {  LOM_VIEW_net_turn_sync_1973 eng_dbg_free(q, eng_dbg_file, 0x3eb, 0); }
};
struct G6Pl8 {
    lom_iptr a; int b, c, d, e;
    G6Pl8(lom_iptr a_, int b_, int c_, int d_, int e_) {  LOM_VIEW_net_turn_sync_1977 a = a_; b = b_; c = c_; d = d_; e = e_; }
    static void *operator new(__SIZE_TYPE__ n) { LOM_VIEW_net_turn_sync_1978 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *q) {  LOM_VIEW_net_turn_sync_1979 eng_dbg_free(q, eng_dbg_file, 0x3eb, 0); }
};
struct G6PlB {
    static void *operator new(__SIZE_TYPE__ n) { LOM_VIEW_net_turn_sync_1982 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *q) {  LOM_VIEW_net_turn_sync_1983 eng_dbg_free(q, eng_dbg_file, 0x3eb, 0); }
};
#include "../records/G6Pl10.h"
#include "../records/G6Pq.h"
struct G6R {
    int l, t, r, b;
    G6R() {  LOM_VIEW_net_turn_sync_1997 g_583650 += 0x10; b = 0; r = 0; t = 0; l = 0; }
    G6R(int l_, int t_, int r_, int b_) {  LOM_VIEW_net_turn_sync_1998 g_583650 += 0x10; l = l_; t = t_; r = r_; b = b_; }
    G6R(const G6R &o) {  LOM_VIEW_net_turn_sync_1999 g_583650 += 0x10; l = o.l; t = o.t; r = o.r; b = o.b; }
    ~G6R() {  LOM_VIEW_net_turn_sync_2000 g_583650 -= 0x10; }
};
#include "../records/G6Pr.h"
struct G6Pl16 : G6PlB {
    int a, b;
    G6Pl16(int x, int y) {  LOM_VIEW_net_turn_sync_2009 g_58362c += 8; b = x; a = y; }
};
#include "../records/G6Rc.h"
struct G6Pl2k : G6PlB {
    G6Pl4 *a; G6Pl4  *b;
    G6Rc r[4];
    int z;
    G6Pl2k(G6Pl4 *a_, G6Pl4 *b_, G6Rc *r0, G6Rc *r1, G6Rc *r2, G6Rc *r3)
    { LOM_VIEW_net_turn_sync_2021
        g_583658 += 0x4c;
        a = a_;
        b = b_;
        r[0] = *r0;
        r[1] = *r1;
        r[2] = *r2;
        r[3] = *r3;
        z = 0;
    }
    ~G6Pl2k();
};
#include "../records/G6Mv.h"
extern int g_58676c, g_586774, g_5867b0, g_5867a8, g_5867a4, g_5867a0, g_5867b4;
struct G6Pl3 : G6PlB {
    lom_iptr a; lom_iptr b; lom_iptr c; int d; lom_iptr e;
    int f;
    void f4958e0();
    void button_set_pressed(int on);
    G6Pl3(lom_iptr a_, lom_iptr b_, int c_, lom_iptr e_) {  LOM_VIEW_net_turn_sync_2040 g_583654 += 0x18; a = a_; b = b_; c = c_; e = e_; d = 0; f4958e0(); }
};
#include "../records/G6Pl5.h"
#include "../records/G6Pl5b.h"
struct G6Pl6 : G6PlB {
    int l, t, r, b;
    G6Pl6(int l_, int t_, int r_, int b_) {  LOM_VIEW_net_turn_sync_2058 g_583650 += 0x10; l = l_; t = t_; r = r_; b = b_; }
};
struct G6Imp {
    int kind;
    void *p;
    G6Imp();
    ~G6Imp();
    static void *operator new[](__SIZE_TYPE__ n) { LOM_VIEW_net_turn_sync_2065 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *q) {  LOM_VIEW_net_turn_sync_2066 if (q) eng_dbg_free(q, eng_dbg_file, 0x3f6, 0); }
    void graphic_slot_release();
    int graphic_bounds(G5Rect *r, int x, int y);
    unsigned f493520();
    void f4935a0(int a);
    int graphic_draw(G6Pl *pl, int x, int y, int a, int b);
};
#include "../records/G6Pay2.h"
#include "../records/G6Sc.h"
#include "../records/G6Res.h"
extern G6Res g_5cd34c;

#include "../records/G6ImpArr.h"
extern G6ImpArr imp_table;
#include "../records/G6C3.h"
#include "../records/G6Adv_2.h"
extern "C" void *__cdecl memmove(void *, const void *, unsigned);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
#include "../records/G6Buf.h"
extern G6Buf g_583640;
extern unsigned char g_583630;
#include "../records/G6Font.h"
#include "../records/G6Tx.h"
int __stdcall f47f420(char *, int, int, int);
#include "../records/G6Ui.h"
extern G6Ui *game_script_vm;

struct G6Nd {
    struct G6It *it;
    G6Nd *next;
    unsigned char c8;
    G6Nd();
    ~G6Nd();
    static void *operator new(__SIZE_TYPE__ n) { LOM_VIEW_net_turn_sync_2225 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *q) {  LOM_VIEW_net_turn_sync_2226 eng_dbg_free(q, eng_dbg_file, 0x3eb, 0); }
};
#include "../records/G6Cr.h"
#include "../../types/g6iq.h"
#include "../records/G6Pm.h"
extern G6Pm g_5ae958;

#include "../records/G6Mq.h"
#include "../records/G6Lst.h"
struct __attribute__((aligned(8))) G6Sl {
    G6Ev e[20];
    int n;
    G6Sl();
    ~G6Sl();
    int formation_get_point(G6Ev *out, int i);
    void formation_set_points(G6Ev *src, int cnt);
    static void *operator new(__SIZE_TYPE__ n) { LOM_VIEW_net_turn_sync_2286 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *q) {  LOM_VIEW_net_turn_sync_2287 eng_dbg_free(q, eng_dbg_file, 0x3eb, 0); }
};
#include "../records/G6Sa.h"
extern G6Sa g_5aebd0;
extern int g_5ae9c4, map_height;
#include "../records/G6Gx.h"
extern G6Gx g_5aa12c;
void __cdecl f45a360(int *, int *, char);
#include "../records/G6Sh.h"

extern G6Pe player_table[16];
#include "../records/G6Xx.h"
struct G6Hk {
    int k; char lom_gap_0[4]; int  a; lom_iptr b;
    G6Hk();
    ~G6Hk();
    static void *operator new[](__SIZE_TYPE__ n) { LOM_VIEW_net_turn_sync_2318 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) {  LOM_VIEW_net_turn_sync_2319 eng_dbg_free(p, eng_dbg_file, 0x3fa, 0); }
};
extern "C" __declspec(dllimport) int __stdcall g_54d284(void *, int, int, int, int);
#include "../records/G6Tab.h"

#include "../records/G6Rs.h"
extern int g_583718;
extern int g_583730; extern lom_iptr g_583734;
struct G6Rt {
    int l, t, r, b;
    void set(int l_, int t_, int r_, int b_) {  LOM_VIEW_net_turn_sync_2349 t = t_; b = b_; l = l_; r = r_; }
};
extern G6Rt g_584ab8;
extern G6Pl g_5836f8;
void __cdecl f4f5370(void *, lom_iptr, lom_iptr);
void __cdecl f4f5410(void *);

#include "../records/G6Sn.h"

#include "../records/G6Mp.h"

extern unsigned char g_5836cc;
extern int g_5aec3c;

#include "../records/G6Gs.h"
extern int g_58371c;
extern unsigned pixel_red_shift, g_5853f0, pixel_green_shift, g_5853f8, pixel_blue_shift, g_585400;
#include "../records/G6Dsc.h"
extern G6Dd *dd_object;
extern G6Dsc g_583660;
extern int imp_surface_desc_ready, g_58372c;
extern G6Dds *g_585178;
extern int g_583724, g_583728;

#include "../records/G6Sk.h"

void __cdecl f4f46f0(G6Hd *h, G6Fr *f, void *dst, int a, int b);
#include "../records/G6Sw.h"

extern "C" char *strncpy(char *, const char *, unsigned);
#define G2C(T, o) (*(T *)((char *)this + (o)))
#include "../../types/g8_records.h"
#include "../records/G8Gs.h"
#include "../records/G8N.h"
#include "../records/G8Pool.h"
int __stdcall f53385e(void *p, const char *file, int line, int z);

#include "../records/G8Qa.h"
#include "../records/G8Cn.h"

int __cdecl f4a2380(const char *name, char *buf) __asm__("__Z20gfx_load_lbm_palettePKcl");
void *__stdcall eng_dbg_alloc(int, const char *, int, int);
extern int current_player;
#include "../records/G8Q5.h"
#include "../records/G8Q6.h"

#include "../records/G8Q7.h"
#include "../records/G8Q8.h"
#include "../records/G8Rk.h"

#include "../records/G8Vm.h"
#include "../records/G8Q9.h"
#include "../records/G8Pl.h"
#include "../records/G8It.h"
#include "../records/G8Ob.h"
#include "../records/G8Im.h"
#include "../records/G8Ra.h"
#include "../records/G8Ls.h"
int __cdecl f53a090(char *buf, const char *fmt, ...);

#include "../records/G8Mgr.h"
#include "../records/G8Sy.h"
#include "../records/G8Sg.h"
#include "../records/G8Rd.h"
#include "../records/G8Rc.h"
#include "../records/G8Ent.h"
#include "../../types/g8_records_2.h"
#include "../records/G8Un.h"
#include "../records/G8Tab.h"
#include "../records/G8Gst.h"
#include "../records/G8Bt.h"

void __stdcall player_send_set_data(int a, int b, int c, int d);
extern "C" int f539660(const void *, int, int, void *);
extern "C" int f5397f0(void *, int, int, void *);
#include "../records/G8Tb.h"
#include "../records/G8Bs.h"

#include "../records/G8Sl.h"
#include "../records/G8Rv.h"
void __stdcall player_send_set_name(int a, const char *s);
int __stdcall army_send_free_prisoners(int a, int b, int c, char d);
int __stdcall army_send_stealth_mode(int a, int b);
int __stdcall army_send_prisoner_and_escort(int a, int b);
#pragma pack(push, 1)
#include "../../types/g8pn.h"
#pragma pack(pop)
#include "../records/G8Tn.h"

#include "../records/G8Pa.h"
#include "../records/G8Qb_2.h"
struct G8Ar {
    int cap;
    int cnt;
    int *data;
    void quest_list_free();
    void quest_list_dtor_thunk();
    void quest_list_push(int *s);
    int f4c3ce0(int n) __asm__("__ZN4G8Ax16quest_list_allocEi");
    int quest_list_find(int v);
    int *quest_list_at(int i);
    int quest_list_set_status(int i, char c);
    int quest_list_remove(int i);
    int quest_list_read(void *fp);
    int quest_list_write(void *fp);
    void quest_list_enum(int a0, lom_svpay a1, G8Vm *vm);
};
#include "../records/G8Bm.h"
#include "../records/G8Th.h"

