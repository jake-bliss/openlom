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

#define LOM_MAP_LOC_X LOM_VIEW_script_ops_h_d_132
#define LOM_MAP_LOC_Y LOM_VIEW_script_ops_h_d_133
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
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z);     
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
    static void *operator new(__SIZE_TYPE__ n) { LOM_VIEW_script_ops_h_d_305 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) {  LOM_VIEW_script_ops_h_d_306 eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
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
    { LOM_VIEW_script_ops_h_d_477
        if (p)
            eng_dbg_free(p, eng_dbg_file, 0x3f6, 0);
    }
};
#include "../records/Cls50.h"

#pragma once

#define LOM_GS_REPORT_SYM __asm__("__ZN4E3Gs27script_report_current_errorEv")
#define LOM_GS_SET_ERROR_SYM __asm__("__ZN4G9Sx26script_raise_error_messageEPc")
#define LOM_GS_THROW_VIEW LOM_VIEW_script_ops_h_d_623
#define LOM_GS_POP_VIEW LOM_VIEW_script_ops_h_d_631
#include "../../types/script.h"

typedef void (__cdecl *ScriptOp)(GameScript *vm);

inline void vm_push_valarg(GameScript *vm, ScriptValue v)
{ LOM_VIEW_script_ops_h_d_740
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
{ LOM_VIEW_script_ops_h_d_751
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
{ LOM_VIEW_script_ops_h_d_765
    switch (v.tag & 0xff) {
    case 1: *out = v.i; return 1;
    case 2: *out = v.i * (1.0 / 256.0); return 1;
    case 4: *out = v.f; return 1;
    }
    return 0;
}
static inline int vm_decode_all3(const ScriptValue *p, int *oi, int *of, float *ff)
{ LOM_VIEW_script_ops_h_d_774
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
{ LOM_VIEW_script_ops_h_d_795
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
{ LOM_VIEW_script_ops_h_d_816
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
{ LOM_VIEW_script_ops_h_d_867
    switch (v.tag & 0xff) {
    case 1: *o = lom_cld(8, &(v.i)); return 1;
    case 2: *o = v.i >> 8; return 1;
    case 4: *o = (int)v.f; return 1;
    }
    return 0;
}

static inline void vm_push_tp(GameScript *vm, unsigned t, int p)
{ LOM_VIEW_script_ops_h_d_899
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
{ LOM_VIEW_script_ops_h_d_938
    switch (p->tag & 0xff) {
    case 1: *oi = lom_cld(8, &(p->i)); return 1;
    case 2: *oi = p->i >> 8; return 1;
    case 4: *oi = (int)p->f; return 1;
    }
    return 0;
}
static inline int vmc_dec_int_v(ScriptValue p, int *oi)
{ LOM_VIEW_script_ops_h_d_947
    switch (p.tag & 0xff) {
    case 1: *oi = p.i; return 1;
    case 2: *oi = p.i >> 8; return 1;
    case 4: *oi = (int)p.f; return 1;
    }
    return 0;
}
static inline int vmc_decode_v(ScriptValue p, int *a, int *b, float *c)
{ LOM_VIEW_script_ops_h_d_956
    return script_value_decode(&p, a, b, c);
}
static inline int vmc_dec_int_tp(unsigned tag, int payload, int *oi)
{ LOM_VIEW_script_ops_h_d_960
    switch (tag & 0xff) {
    case 1: *oi = payload; return 1;
    case 2: *oi = payload >> 8; return 1;
    case 4: *oi = (int)*(float *)&payload; return 1;
    }
    return 0;
}
static inline ScriptDictEntry *vmc_find(GameScript *vm, ScriptDict *d, unsigned tag, int key)
{ LOM_VIEW_script_ops_h_d_969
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
{ LOM_VIEW_script_ops_h_d_1147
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
{ LOM_VIEW_script_ops_h_d_1181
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
struct S12Tsp : Entity {
    int f50c1c0(int a, int b, int c);
    S12Sub *map_get();
    void f4166d0(int, int);
    void f4f6890(int, int, int);
    int f50c7f0() __asm__("__ZN1T17tsprite_all_readyEv");
    int f50c980();
    int f50f790() __asm__("__ZN7T50f79023tsprite_is_great_templeEv");
};
#include "../records/S12City.h"

#include "../../types/rgb6.h"
struct LoB {
    R6 *arr;
    char p04[8];
    int n;
    char lom_gap_0[4]; char p10[0x1b8 - 0x10];
    char lom_gap_1[24]; int ready;
    void region_map_label_connectivity();
    int eqb(int x, int y) {  LOM_VIEW_script_ops_h_d_1418 short v = arr[x].b; return v == arr[y].b; }
    int eqc(int x, int y) {  LOM_VIEW_script_ops_h_d_1419 short v = arr[x].c; return v == arr[y].c; }
};
extern LoB region_map;
 
inline int same_region(unsigned f, int la, int le)
{ LOM_VIEW_script_ops_h_d_1424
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
    static void *operator new[](__SIZE_TYPE__ n) { LOM_VIEW_script_ops_h_d_1555 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) {  LOM_VIEW_script_ops_h_d_1556 eng_dbg_free(p, eng_dbg_file, 0x3fa, 0); }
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
    static void *operator new[](__SIZE_TYPE__ n) { LOM_VIEW_script_ops_h_d_1672 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) {  LOM_VIEW_script_ops_h_d_1673 eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
};
#include "../records/ArmyRd.h"

#include "../../types/obj_slot16.h"
extern unsigned map_terrain_sprite_delta_proc;
extern int tsprite_delta_proc_data;

struct OhdTS;
struct OhdTT {
    int f50d030(int a) __asm__("__ZN6Pool3024tsprite_type_table_allocEi");
    int f50d140(OhdTS *s) __asm__("__ZN1T15tsprite_add_recEP1S");
};
extern OhdTT g_5cd304;
extern char g_573ab0[];
extern char g_573ac4[];
struct OhdTS {
    char b0[0x14];
    char lom_gap_0[20]; ScriptValue val;
    char rest[0x30 - 0x1c];
    OhdTS() {  LOM_VIEW_script_ops_h_d_1702 f50cdf0(); }
    ~OhdTS() {  LOM_VIEW_script_ops_h_d_1703 f50ce40(); }
    void f50cdf0() __asm__("__ZN10S_75d4237cC1Ev");
    void f50ce40() __asm__("__Z17tsprite_count_decv");
char lom_gap_1[12]; };
struct OhdGS : GameState {
    void f50d850(int a, int b, int c) __asm__("__ZN4GS5022map_add_terrain_spriteEiii");
    void f50d3e0(int a, int b, int c) __asm__("__ZN3Q5027net_send_add_terrain_spriteEiii");
};
extern char msg_no_terrain_sprite[];
struct OhdMap : Map {
    int f4a6dd0(Entity *e, int a, int b) __asm__("__ZN3Map11move_entityEP6Entityii");
};
struct OhdBE {
    void f4225a0(Entity *e, int a) __asm__("__ZN2Ar15army_enter_siteEPS_i");
};
struct OhdTsp : Entity {
    void f50ca10() __asm__("__ZN7T50ca1016tsprite_reoccupyEv");
};
struct OhVMd : GameScript {
    ScriptValue pop_raise_inline()
    { LOM_VIEW_script_ops_h_d_1723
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
struct OhdTsp3 : Entity {
    int f50fe80() __asm__("__ZN4Self24tsprite_get_barter_valueEv");
    int f50f7b0(int *r) __asm__("__ZN7T50f7b014tsprite_50f7b0EPi");
    void f5108f0(int v) __asm__("__ZN7T5108f026tsprite_set_doorway_statusEj");
};
struct OhdCF {
    int f452a50(int a) __asm__("__lom_abi_00177e8d5d");
};
extern OhdCF map_entity_table;
extern char g_5567d8[];
extern char msg_invalid_destination[];
extern char g_573ed8[];
extern char g_573ec0[];
extern char msg_army_not_found[];
struct OhdArmy : Entity {
    void f420b80(int a, int b, int c, int d, int e, int f) __asm__("__ZN5ArmyW20army_order_long_moveEiiiiii");
    int f421880(int a) __asm__("__ZN4Self21army_partial_strengthEi");
};
extern char g_573f18[];
struct OhdTab {
    Entity *f4f6000(int id) __asm__("__ZN11EntityTable3getEi");
};
struct OhdUnit {
    void f420b80(int loc, int fl, int a, int id, int b, int c) __asm__("__ZN5ArmyW20army_order_long_moveEiiiiii");
};
struct __attribute__((aligned(8))) OhdUnit2 {
    char p00[0x1c];
    char lom_gap_0[28]; int location;
    char lom_gap_1[4]; char p20[0x44 - 0x20];
    char lom_gap_2[36]; int face;
    char lom_gap_3[4]; char p48[0x54 - 0x48];
    char lom_gap_4[12]; unsigned mv;
    void f420b80(int loc, int fl, int a, int id, int b, int c) __asm__("__ZN5ArmyW20army_order_long_moveEiiiiii");
    int f420890(int) __asm__("__ZN4Self14army_tu_420890Ei");
};
struct OhdMapQ : Map {
    int f4a6f60(int, unsigned) __asm__("__ZN7M4a6f6020map_nearest_free_locEii");
};
extern char msg_invalid_location[];
extern char g_573f7c[];
int __stdcall f413180(int a);
extern char g_573e94[];
struct OhdMrg {
    int f415610(EngUnit *) __asm__("__ZN5ArmyH19army_can_merge_withEPS_");
    int f415fd0(EngUnit *) __asm__("__ZN5ArmyW10army_mergeEPS_");
};
struct __attribute__((aligned(8))) OhdSim {
    char b[0x5dc];
    void f411610() __asm__("__ZN5ArmyCC1Ev");
    void f411910() __asm__("__ZN5ArmyCD1Ev");
    void f4117f0(int a) __asm__("__ZN5ArmyH14army_tu_4117f0Ej");
    int f415610(OhdSim *o) __asm__("__ZN5ArmyH19army_can_merge_withEPS_");
    OhdSim() {  LOM_VIEW_script_ops_h_d_1789 f411610(); }
    ~OhdSim() {  LOM_VIEW_script_ops_h_d_1790 f411910(); }
char lom_gap_0[916]; };
struct OhdUN { void f415170(OhdSim *s, int a) __asm__("__ZN5ArmyU22army_copy_masked_unitsEPS_j"); };
