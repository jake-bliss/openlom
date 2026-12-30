#pragma once
#include "../../types/sound_manager.h"
#include "../core/script_values.h"
#pragma once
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

#define LOM_MAP_LOC_X LOM_VIEW_script_ops_w4c6_135
#define LOM_MAP_LOC_Y LOM_VIEW_script_ops_w4c6_136
#include "../../types/map.h"

#include "../../types/res_mgr.h"

#include "../records/LocObs_2.h"
#include "../records/MapGuard.h"

#include "../records/Rec1k.h"

#include "../../types/player.h"

#define LOM_GSTATE_483BE0_SYM __asm__("__ZN5G5GsG17map_delete_entityEP4G5VE")
#include "../../types/game_state.h"

extern GameState g_state;                        
extern Entity g_bldg_neutral;                 
extern char g_move_cs[];                         
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern char eng_dbg_file[];                      
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");     
void *__stdcall eng_dbg_alloc(int, const char *, int, int);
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
    static void *operator new(__SIZE_TYPE__ n) { LOM_VIEW_script_ops_w4c6_308 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) {  LOM_VIEW_script_ops_w4c6_309 eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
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
    { LOM_VIEW_script_ops_w4c6_480
        if (p)
            eng_dbg_free(p, eng_dbg_file, 0x3f6, 0);
    }
};
#include "../records/Cls50.h"

#pragma once

#define LOM_GS_REPORT_SYM __asm__("__ZN4E3Gs27script_report_current_errorEv")
#define LOM_GS_SET_ERROR_SYM __asm__("__ZN4G9Sx26script_raise_error_messageEPc")
#define LOM_GS_THROW_VIEW LOM_VIEW_script_ops_w4c6_626
#define LOM_GS_POP_VIEW LOM_VIEW_script_ops_w4c6_634
#include "../../types/script.h"

typedef void (__cdecl *ScriptOp)(GameScript *vm);

inline void vm_push_valarg(GameScript *vm, ScriptValue v)
{ LOM_VIEW_script_ops_w4c6_743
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
{ LOM_VIEW_script_ops_w4c6_754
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
{ LOM_VIEW_script_ops_w4c6_768
    switch (v.tag & 0xff) {
    case 1: *out = v.i; return 1;
    case 2: *out = v.i * (1.0 / 256.0); return 1;
    case 4: *out = v.f; return 1;
    }
    return 0;
}
static inline int vm_decode_all3(const ScriptValue *p, int *oi, int *of, float *ff)
{ LOM_VIEW_script_ops_w4c6_777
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
{ LOM_VIEW_script_ops_w4c6_798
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
{ LOM_VIEW_script_ops_w4c6_819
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
{ LOM_VIEW_script_ops_w4c6_870
    switch (v.tag & 0xff) {
    case 1: *o = lom_cld(8, &(v.i)); return 1;
    case 2: *o = v.i >> 8; return 1;
    case 4: *o = (int)v.f; return 1;
    }
    return 0;
}

static inline void vm_push_tp(GameScript *vm, unsigned t, int p)
{ LOM_VIEW_script_ops_w4c6_902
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

void *__stdcall script_dbg_alloc(int size, const char *file, int line, int z) __asm__("_lom_storm_SMemAlloc");   
void __stdcall script_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");      

static inline int vmc_dec_int(const ScriptValue *p, int *oi)
{ LOM_VIEW_script_ops_w4c6_941
    switch (p->tag & 0xff) {
    case 1: *oi = lom_cld(8, &(p->i)); return 1;
    case 2: *oi = p->i >> 8; return 1;
    case 4: *oi = (int)p->f; return 1;
    }
    return 0;
}
static inline int vmc_dec_int_v(ScriptValue p, int *oi)
{ LOM_VIEW_script_ops_w4c6_950
    switch (p.tag & 0xff) {
    case 1: *oi = p.i; return 1;
    case 2: *oi = p.i >> 8; return 1;
    case 4: *oi = (int)p.f; return 1;
    }
    return 0;
}
static inline int vmc_decode_v(ScriptValue p, int *a, int *b, float *c)
{ LOM_VIEW_script_ops_w4c6_959
    return script_value_decode(&p, a, b, c);
}
static inline int vmc_dec_int_tp(unsigned tag, int payload, int *oi)
{ LOM_VIEW_script_ops_w4c6_963
    switch (tag & 0xff) {
    case 1: *oi = payload; return 1;
    case 2: *oi = payload >> 8; return 1;
    case 4: *oi = (int)*(float *)&payload; return 1;
    }
    return 0;
}
static inline ScriptDictEntry *vmc_find(GameScript *vm, ScriptDict *d, unsigned tag, int key)
{ LOM_VIEW_script_ops_w4c6_972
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
int __cdecl c3_sprintf(char *buf, const char *fmt, ...) __asm__("_sprintf");     
char * __fastcall c3_val_text(GameScript *vm, int edx_unused, unsigned tag, lom_svpay payload, int z);    
#define vm_push_value vm_push_valarg
#define vm_decode vm_decode_all3
#define vm_decode_t vm_decode_tagpayload
#define vm_decode_if vm_decode_int_float

#pragma intrinsic(strcmp, strcpy, strlen)

static inline void opsa_push_float(GameScript *vm, float f)
{ LOM_VIEW_script_ops_w4c6_1150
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
{ LOM_VIEW_script_ops_w4c6_1184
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
    void region_map_label_connectivity() __asm__("__ZN4G9Tm29region_map_label_connectivityEv");
    int eqb(int x, int y) {  LOM_VIEW_script_ops_w4c6_1421 short v = arr[x].b; return v == arr[y].b; }
    int eqc(int x, int y) {  LOM_VIEW_script_ops_w4c6_1422 short v = arr[x].c; return v == arr[y].c; }
};
extern LoB region_map;
 
inline int same_region(unsigned f, int la, int le)
{ LOM_VIEW_script_ops_w4c6_1427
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
    static void *operator new[](__SIZE_TYPE__ n) { LOM_VIEW_script_ops_w4c6_1558 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) {  LOM_VIEW_script_ops_w4c6_1559 eng_dbg_free(p, eng_dbg_file, 0x3fa, 0); }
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
    static void *operator new[](__SIZE_TYPE__ n) { LOM_VIEW_script_ops_w4c6_1675 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) {  LOM_VIEW_script_ops_w4c6_1676 eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
};
#include "../records/ArmyRd.h"

#include "../../types/obj_slot16.h"
extern unsigned map_terrain_sprite_delta_proc;
extern int tsprite_delta_proc_data;

#include "../records/W2NetS.h"
#include "../../types/w2gm.h"
#include "../records/W2Sel.h"
#include "../records/W2Res.h"
#include "../records/W2Sort.h"
#include "../records/W2Map.h"
#include "../records/W2Net.h"
#include "../records/W2Unt.h"
#include "../records/W2Snd.h"
#include "../records/W2GS.h"
#include "../records/W2Tip.h"
#include "../records/W2Mus.h"
#include "../records/W2Scr.h"
#include "../records/W2Wrap.h"
#include "../records/W2Ev.h"
#include "../records/W2Loc.h"
#include "../records/W2Bart.h"
#include "../records/W2Reg.h"
#include "../records/W2Wall.h"
#include "../records/W2U.h"
#include "../records/W2Ln.h"
#include "../records/W2PG.h"
#include "../records/W2Ar.h"
#include "../../types/w2sp.h"
#include "../records/W2Gp.h"
#include "../records/W2Pl.h"
#include "../records/W2Dl.h"
#include "../records/W2PR.h"
#include "../records/W2K7.h"
#include "../records/W2Mu.h"
void __cdecl f51bc30();
extern char g_5ae958[];
extern char g_5cd358[];
extern char g_5cd2ec[];
extern SoundManager g_585408;
extern char g_5a9e04[];
extern char music_stream[];
extern char g_5864f4[];
extern char g_584d60[];
extern char g_5876d0[];
extern char g_572944[];

extern char g_5aee78[];

extern int map_height;
extern char g_584cd4[];
extern char imp_table[];
extern char g_5ae8e8[];
extern char spell_cast_data[];
extern char spell_request_queue[];
extern char g_55b458[];
extern W2NetS *network_session;
extern char net_multiplayer_options[];
extern char g_5557b8[];
void __cdecl f453010(EngKind3 *k, GameScript *vm, ScriptValue v);
extern char g_55c6f4[];
extern char g_55c478[];
extern char g_55d918[];
extern char g_55d8f0[];
extern "C" void *memset(void *, int, unsigned);
#pragma intrinsic(memset)

#include "../records/B4051c0.h"
#include "../records/B406140.h"
#include "../records/B406a30.h"
#include "../records/B4070a0.h"
#include "../records/B407860.h"
#include "../records/B4078c0.h"
#include "../records/B407c10.h"
#include "../records/B40b4d0.h"
#include "../records/B40bf30.h"
#include "../records/B40c9c0.h"
#include "../records/B40ca40.h"
#include "../records/B40d660.h"
#include "../records/B40e120.h"
#include "../records/B40f140.h"
#include "../records/B40f4e0.h"
#include "../records/B410d10.h"
#include "../records/B410d50.h"
#include "../records/B4275c0.h"
#include "../records/B427720.h"
#include "../records/B427d70.h"
#include "../records/B428840.h"
#include "../records/B428860.h"
#include "../records/B428c10.h"
#include "../records/B428c40.h"
#include "../records/B428f70.h"
#include "../records/B42e080.h"
#include "../records/B432430.h"
#include "../records/B4339d0.h"
#include "../records/B43b7b0.h"
#include "../records/B44d560.h"
#include "../records/B453340.h"
#include "../records/B460de0_2.h"
#include "../records/B460e40.h"
#include "../records/B472740.h"
#include "../records/B477fa0.h"
#include "../records/B478070.h"
#include "../records/B478920.h"
#include "../records/B478b80.h"
#include "../records/B479a00.h"
#include "../records/B479b40.h"
#include "../records/B479c30.h"
#include "../records/B47a830.h"
#include "../records/B481590.h"
#include "../records/B4819c0.h"
#include "../records/B482ac0.h"
#include "../records/B483be0.h"
#include "../records/B484a20.h"
#include "../records/B484dc0.h"
#include "../records/B484f40.h"
#include "../records/B486b80.h"
#include "../records/B486d30.h"
#include "../records/B486d90.h"
#include "../records/B486e00.h"
#include "../records/B489710.h"
#include "../records/B491b60.h"
#include "../records/B491ec0.h"
#include "../records/B4923e0.h"
#include "../records/B492760.h"
#include "../../types/w2b_records.h"
#include "../records/B497d80.h"
#include "../records/B49a270.h"
#include "../records/B49fb50.h"
#include "../records/B4a1e00.h"
#include "../records/B4a2d20.h"
#include "../records/B4a4510.h"
#include "../records/B4a61e0.h"
#include "../records/B4b0e30.h"
#include "../records/B4b1db0.h"
#include "../records/B4b32c0.h"
#include "../records/B4b3620.h"
#include "../records/B4b3cb0.h"
#include "../records/B4b6030.h"
#include "../records/B4b6520.h"
#include "../records/B4b6af0.h"
#include "../records/B4b80a0.h"
#include "../records/B4b9d60.h"
#include "../records/B4bde30.h"
#include "../records/B4bef40.h"
#include "../records/B4befb0.h"
#include "../records/B4bf000.h"
#include "../records/B4c0300.h"
#include "../records/B4c03b0.h"
#include "../records/B4c19b0.h"
#include "../records/B4c3a30.h"
#include "../records/B4c8d40_2.h"
#include "../records/B4f1b70.h"
#include "../records/B4fd540.h"
#include "../records/B4fffc0.h"
#include "../records/B5004f0.h"
#include "../records/B5005f0.h"
#include "../records/B500780.h"
#include "../records/B505750.h"
#include "../records/B505a30.h"
#include "../records/B505a50.h"
#include "../records/B50b9a0.h"
#include "../records/B50b9d0.h"
#include "../records/B512240.h"
#include "../records/B5122a0.h"
#include "../records/B51b020.h"
#include "../records/B521e30.h"
#include "../records/B522000.h"
#include "../records/B528ff0.h"
#include "../records/B52b1d0.h"
#include "../records/B52b1f0.h"
#include "../records/B52b640.h"
#include "../records/B52bd30.h"
#include "../records/B52d140.h"
#include "../records/B52fab0.h"
extern B428f70 *g_5788c4;
extern B453340 *g_5792f8;
extern B4a4510 *lightning_current;
extern B410d10 *g_5aee88;
extern B410d50 *g_5aee9c;

extern char g_584ca8[];
extern char hotkey_table[];

extern char g_5863bc[];

extern char g_5869f4[];

extern char g_5aa12c[];

extern char map_entity_table[];
 
extern char g_5aee8c[];
extern char g_5aeea0[];
extern char g_5aeeb0[];
extern char g_5aeec0[];
extern char g_5aeed0[];
extern char quest_definition_table[];
extern char g_5cd328[];
extern char g_5cd334[];
extern char g_5cd340[];
extern char g_5cd34c[];
 
extern char g_555754[];
extern char g_555764[];
extern char g_5557c8[];
extern char msg_no_army[];
extern char g_555e24[];
extern char g_555ea0[];
extern char g_555ff0[];
extern char g_557570[];
extern char g_55b488[];
extern char g_55c39c[];
extern char g_55c42c[];
extern char g_55c700[];
extern char g_55c988[];
extern char g_55cd84[];
extern char msg_no_filename[];
extern char g_55d4a0[];
extern char g_55d5e4[];
extern char g_572684[];
extern char msg_failed[];
extern char g_573398[];
extern char g_5743c4[];
extern int current_artifact_id;
extern int g_555d70;
extern int g_555d74;
extern int stealth_seen_image;
extern int detect_thief_image;
extern int g_58678c;
extern int g_586790;
extern int g_5867a0;
extern int g_5a9dec;
extern int g_5a9e40;
extern int g_5aa644;
extern int combat_attacker_army_id;
extern int combat_defender_army_id;
void __cdecl f453070(EngKind3 *k, int id);

extern char combat_attacker_army[];
extern char combat_defender_army[];
extern "C" __declspec(dllimport) int __stdcall GetCursorPos(void *);

static inline int w2b_cvt_f(const ScriptValue *p, float *h)
{ LOM_VIEW_script_ops_w4c6_2071
    switch (p->tag & 0xff) {
    case 1: *h = (float)p->i; return 1;
    case 2: *h = (float)(p->i * (1.0 / 256.0)); return 1;
    case 4: *h = p->f; return 1;
    }
    return 0;
}

#include "../../types/b449a20_records.h"
#include "../records/B4111d0.h"
extern char g_555738[];
extern char g_555744[];
int * __cdecl f427b80(int id);
#include "../records/B435c70.h"
#include "../records/B406610.h"
#include "../records/B404ee0.h"
struct W2c1VM : GameScript {
    ScriptValue pop_raise_inline()
    { LOM_VIEW_script_ops_w4c6_2091
        ScriptValue v;
        if (sp < stack_limit) {
            ScriptValue *s = stack;
            int n = sp + 1;
            sp = n;
            v = s[n - 1];
            return v;
        }
        raise_error(6);
        v.tag = 0;
        return v;
    }
};
#include "../records/B406020.h"
#include "../records/B47ac30.h"
extern char g_585b94[];
#include "../records/B489560.h"
#include "../records/B493360.h"
#include "../records/B4abe50.h"
#include "../records/B4b1c20.h"
#include "../records/B4b8060.h"
extern char g_55d488[];
#include "../records/B4b9420.h"
#include "../records/B4b9e20.h"
static inline int W2c1ClrErr(GameScript *vm)
{ LOM_VIEW_script_ops_w4c6_2117
    int e = vm->error_code;
    vm->error_code = 0;
    vm->error_aux = 0;
    return e;
}
#include "../records/B474e70.h"
extern char g_55d838[];
int __cdecl f4bcae0(int a, int *out);
#include "../records/B4beef0.h"
extern char msg_no_doodad[];
extern char g_572924[];
extern char g_572970[];
extern char g_57299c[];
#include "../records/B505970.h"
#include "../records/B5059d0.h"
#include "../records/B51a860.h"
#include "../records/B4e7400.h"
#include "../records/B4ed190.h"
extern int g_5cd2f0;
extern char *g_5cd2f4;
extern char g_5d2f10[];
extern char g_574168[];
#include "../records/B4d61e0.h"
 
struct W2c2VM : GameScript {
    ScriptValue pop_raise_inline()
    { LOM_VIEW_script_ops_w4c6_2144
        ScriptValue v;
        if (sp < stack_limit) {
            ScriptValue *s = stack;
            int n = sp + 1;
            sp = n;
            v = s[n - 1];
            return v;
        }
        raise_error(6);
        v.tag = 0;
        return v;
    }
};
extern char g_5557ac[];
extern char g_5557b8[];
#include "../records/B529360.h"
#include "../records/B52b090.h"
extern char g_555de4[];
extern char g_5ae8e8[];
#include "../records/B463010.h"
#include "../records/B407cc0_2.h"
#include "../records/B4b7bc0.h"
#include "../records/B4bcb60.h"
#include "../records/B4bfdf0.h"
#include "../records/B491c20.h"
#include "../records/B508f70.h"
extern char terrain_types[];
extern char g_579274[];
extern char g_572950[];
#include "../records/B49a3e0.h"
#include "../records/B5059a0.h"
#include "../records/B4747d0.h"
#include "../records/B4896e0.h"
#include "../records/B500710.h"
#include "../records/B498830.h"
#include "../records/B4c3b20.h"
#include "../records/B4c8fe0.h"
 
#include "../records/B4927c0.h"
extern char g_555fa0[];
extern char g_555fc8[];
#include "../records/B407ba0.h"
struct W2c3VM : GameScript {
    ScriptValue pop_raise_inline()
    { LOM_VIEW_script_ops_w4c6_2189
        ScriptValue v;
        if (sp < stack_limit) {
            ScriptValue *s = stack;
            int n = sp + 1;
            sp = n;
            v = s[n - 1];
            return v;
        }
        raise_error(6);
        v.tag = 0;
        return v;
    }
};
#include "../records/B435960.h"
#include "../records/B435dd0.h"
#include "../records/B428f40.h"

#include "../records/B4547d0.h"
extern char g_5aa1dc[];
extern char *g_5aa1e4;
#include "../records/B4562f0.h"
#include "../records/B405130.h"
extern char msg_army_not_found[];
#include "../records/B407cf0.h"
#include "../records/B406460.h"
static inline int W2c3ClrErr(GameScript *vm)
{ LOM_VIEW_script_ops_w4c6_2216
    int e = vm->error_code;
    vm->error_code = 0;
    vm->error_aux = 0;
    return e;
}
#include "../records/B485550.h"
#include "../records/B4855c0.h"
#include "../records/B4c4d30.h"
extern char g_585b94[];
#include "../records/B498880.h"
#include "../records/B498e70.h"
extern char msg_no_player[];

#include "../records/B4988d0.h"
#include "../records/B485080.h"
#include "../records/B4bded0.h"
#include "../records/B4bf8d0.h"
extern char g_584488[];
#include "../records/B4c0110.h"
#include "../records/B492850.h"
#include "../records/B505a00.h"
extern char g_5729b4[];
#include "../records/B5047e0.h"
#include "../records/B527820.h"

#include "../records/B407d50.h"
struct W2c4VM : GameScript {
    ScriptValue pop_raise_inline()
    { LOM_VIEW_script_ops_w4c6_2250
        ScriptValue v;
        if (sp < stack_limit) {
            ScriptValue *s = stack;
            int n = sp + 1;
            sp = n;
            v = s[n - 1];
            return v;
        }
        raise_error(6);
        v.tag = 0;
        return v;
    }
};
#include "../records/B424990.h"
extern char g_555d38[];
#include "../records/B5071c0.h"
#include "../records/B432a60.h"
#include "../records/B435d20.h"
#include "../records/B4563b0.h"
#include "../records/B463080.h"
#include "../records/B4062c0.h"
#include "../records/B4927f0.h"
extern char g_557a68[];
#include "../records/B493330.h"
#include "../records/B4928e0.h"
extern char g_55c598[];
#include "../records/B4a0b70.h"
#include "../records/B51ab30.h"
#include "../records/B4ab250.h"
static inline int w2c4_clr_err(GameScript *vm)
{ LOM_VIEW_script_ops_w4c6_2281
    int e = vm->error_code;
    vm->error_code = 0;
    vm->error_aux = 0;
    return e;
}
#include "../records/B4815b0.h"
#include "../records/B4b4630.h"
#include "../records/B4b7df0.h"
extern char g_55d438[];
extern char g_572718[];
extern char msg_no_button[];
extern char g_5728d4[];
extern char g_573a60[];
extern char g_573a3c[];
extern char g_573a18[];
extern char *g_5d2cd8;
#include "../records/B50a030.h"
extern char g_5736d0[];
#include "../records/B500050.h"
extern char g_5730b0[];
extern char g_572af0[];
extern char terrain_types[];
extern int g_5aea44;
extern int *g_5aea50;
#include "../records/B5091c0.h"
#include "../records/B4bdf10.h"

extern char g_5567d8[];
#include "../records/W4c6Tab.h"
#include "../records/W4c6Sp.h"
#include "../../types/w4c6_records.h"
void __stdcall w4c6f539eb0(void *, int, int, void (__stdcall *)());
void __stdcall w4c6f462c80() __asm__("__ZN8G3CHold813release_obj_8Ev");
struct W4c6VM : GameScript {
    ScriptValue w4c6_pop_raise()
    { LOM_VIEW_script_ops_w4c6_2317
        ScriptValue v;
        if (sp < stack_limit) {
            ScriptValue *s = stack;
            int n = sp + 1;
            sp = n;
            v = s[n - 1];
            return v;
        }
        raise_error(6);
        v.tag = 0;
        return v;
    }
};
struct W4c6Lo : LoB { int map_same_region(int a, int b) __asm__("__ZN4G7Tb15map_same_regionEii"); int f521c70(int a, int b) __asm__("__ZN5G11Sm11same_521c70Eii"); };
#include "../records/W4c6Reg.h"
#include "../records/W4c6Army.h"
extern char msg_army_not_found[];
extern char g_573e84[];
extern char g_573e94[];
extern char g_573ea8[];
#define W4C6_FLAGS54(e) (*(unsigned *)((char *)(e) + 0x54))
inline int w4c6_same_region(unsigned f, int la, int le)
{ LOM_VIEW_script_ops_w4c6_2340
    if (f & 0x100000)
        return 1;
    int t = f & 0x40000;
    if (t && (f & 0x80000))
        return 1;
    if (t) {
        if (region_map.ready == 0)
            region_map.region_map_label_connectivity();
        if (la >= 0 && le >= 0 && la < region_map.n && le < region_map.n)
            { R6 *q = region_map.arr; return q[la].b == q[le].b; }
        return 0;
    }
    if (f & 0x80000)
        return ((W4c6Lo *)&region_map)->map_same_region(la, le);
    return 0;
}
inline int w4c6_same_region2(unsigned f, int la, int le)
{ LOM_VIEW_script_ops_w4c6_2358
    if (f & 0x100000)
        return 1;
    int t = f & 0x40000;
    if (t && (f & 0x80000))
        return 1;
    if (t) {
        if (region_map.ready == 0)
            region_map.region_map_label_connectivity();
        if (la >= 0 && le >= 0 && la < region_map.n && le < region_map.n) {
            R6 *q = region_map.arr;
            return q[la].b == q[le].b;
        }
        return 0;
    }
    if (f & 0x80000) {
        if (region_map.ready == 0)
            region_map.region_map_label_connectivity();
        if (la >= 0 && le >= 0 && la < region_map.n && le < region_map.n) {
            R6 *q = region_map.arr;
            return q[la].c == q[le].c;
        }
        return 0;
    }
    return 0;
}
inline int w4c6_same_region3(unsigned f, int la, int le)
{ LOM_VIEW_script_ops_w4c6_2385
    if (f & 0x100000)
        return 1;
    int t = f & 0x40000;
    if (t && (f & 0x80000))
        return 1;
    if (t)
        return ((W4c6Lo *)&region_map)->f521c70(la, le);
    if (f & 0x80000)
        return ((W4c6Lo *)&region_map)->map_same_region(la, le);
    return 0;
}
struct Map;
Map * __cdecl w4c6f4c6fc0() __asm__("__ZN4G9Ct7map_getEv");
#include "../records/W4c6Map.h"
#include "../records/W4c6Sub.h"
#include "../records/W4c6Boat.h"
extern int g_573c38[8];
extern char g_573fc8[];
extern char msg_invalid_destination[];

extern char g_556604[];
extern int g_5cd2f0;
extern char *g_5cd2f4;
extern char msg_set_unit_type_sound_failed[];
extern char g_5741a4[];
int __stdcall w4c6f525190(int a);
int __stdcall w4c6f5251c0(int a);
int __stdcall w4c6f5251f0(int a);
#include "../records/W4c6RmSlot.h"
#include "../records/W4c6RmUnit.h"
extern char g_5742d0[];
struct __attribute__((aligned(8))) W4c6AMod { int d[8]; W4c6AMod() __asm__("__lom_thisret___ZN5G12Ob7f526bf0Ev"); ~W4c6AMod() __asm__("__lom_thisret___ZN5G12Ob7f526c10Ev"); char lom_gap_0[8]; };
#include "../records/W4c6ASlot.h"

struct W4c6Ar {
    char pad[0x5dc - 4];
    virtual void vd(int a);
    W4c6Ar(int owner) __asm__("__ZN5ArmyCC1Ei");
    int f4163a0(W4c6Sl *s) __asm__("__ZN5ArmyH16army_append_slotEP6Slot4c");
    static void *operator new(__SIZE_TYPE__ n) { LOM_VIEW_script_ops_w4c6_2444 return script_dbg_alloc(lom_sz32_fn(n), script_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) {  LOM_VIEW_script_ops_w4c6_2445 script_dbg_free(p, script_dbg_file, 0x3eb, 0); }
char lom_gap_0[912]; };

extern char msg_effective_data_cannot_create_unit[];
extern char msg_add_sprite_army_failed[];
extern char msg_insufficient_memory_add_army[];
extern int g_584ae0;
extern char g_5ae958[];
extern ScriptValue reset_unit_modifiers_proc;
#include "../../types/w4c6gtl.h"
#include "../records/W4c6Pop.h"
struct W4c6Lr { int f529e40(int a, int b, int *o1, int *o2) __asm__("__ZN5D2P9c7vm_convEjiPjPi"); };
#include "../records/W4c6Lv.h"
#include "../records/W4c6Vis.h"
extern W4c6Vis g_5d3830;
#include "../records/W4c6Cs.h"
extern char g_57447c[]; extern char str_mode_wb[]; extern char g_574478[]; extern char g_574474[]; extern char g_574470[];
extern char g_55e438[]; extern char g_574458[]; extern char g_574440[]; extern char g_57442c[];
extern int map_height;
void *__cdecl w4c6f539610(char *name, char *mode);
int __cdecl w4c6f539580(void *f, char *fmt, ...);
void __cdecl w4c6f5394d0(void *f);
int __cdecl w4c6f53a090(char *buf, char *fmt, ...);
#include "../records/W4c6Mp2.h"
extern char g_573efc[];
#include "../records/W4c6Mp3.h"
#include "../records/W4c6Cs2.h"

extern char g_573fb4[]; extern char g_573fa8[]; extern char g_573f8c[];
extern char imp_table[]; extern int surface_memory_bytes; extern char g_573b54[];
struct __attribute__((aligned(8))) W4c6Bm {
    int d[8]; LOM_PAD(16);
    W4c6Bm() {  LOM_VIEW_script_ops_w4c6_2477 f495260(0x20, 0x20); }
    ~W4c6Bm() {  LOM_VIEW_script_ops_w4c6_2478 surface_memory_bytes -= 0x20; surface_free(); }
    void f495260(int a, int b) __asm__("__ZN4G6PlC1Eii");
    void surface_free() __asm__("__ZN4G6Pl12surface_freeEv");
    void f495db0(void *o, int a, int b) __asm__("__ZN5E2Pl37pl_blitEP4E2Spii");
char lom_gap_0[32]; };
#include "../records/W4c6Ob.h"
#include "../records/W4c6Ps.h"
#include "../records/W4c6Ps2.h"
