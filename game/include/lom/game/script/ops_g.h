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

#define LOM_MAP_LOC_X LOM_VIEW_script_ops_g_132
#define LOM_MAP_LOC_Y LOM_VIEW_script_ops_g_133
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
    static void *operator new(__SIZE_TYPE__ n) { LOM_VIEW_script_ops_g_305 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) {  LOM_VIEW_script_ops_g_306 eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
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
    { LOM_VIEW_script_ops_g_477
        if (p)
            eng_dbg_free(p, eng_dbg_file, 0x3f6, 0);
    }
};
#include "../records/Cls50.h"

#pragma once

#define LOM_GS_REPORT_SYM __asm__("__ZN4E3Gs27script_report_current_errorEv")
#define LOM_GS_PUSH_VALUE_SYM __asm__("__ZN10GameScript4pushEj9lom_svpay")
#define LOM_GS_SET_ERROR_SYM __asm__("__ZN4G9Sx26script_raise_error_messageEPc")
#define LOM_GS_THROW_VIEW LOM_VIEW_script_ops_g_623
#define LOM_GS_POP_VIEW LOM_VIEW_script_ops_g_631
#include "../../types/script.h"

typedef void (__cdecl *ScriptOp)(GameScript *vm);

inline void vm_push_valarg(GameScript *vm, ScriptValue v)
{ LOM_VIEW_script_ops_g_740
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
{ LOM_VIEW_script_ops_g_751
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
{ LOM_VIEW_script_ops_g_765
    switch (v.tag & 0xff) {
    case 1: *out = v.i; return 1;
    case 2: *out = v.i * (1.0 / 256.0); return 1;
    case 4: *out = v.f; return 1;
    }
    return 0;
}
static inline int vm_decode_all3(const ScriptValue *p, int *oi, int *of, float *ff)
{ LOM_VIEW_script_ops_g_774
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
{ LOM_VIEW_script_ops_g_795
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
{ LOM_VIEW_script_ops_g_816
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
{ LOM_VIEW_script_ops_g_867
    switch (v.tag & 0xff) {
    case 1: *o = lom_cld(8, &(v.i)); return 1;
    case 2: *o = v.i >> 8; return 1;
    case 4: *o = (int)v.f; return 1;
    }
    return 0;
}

static inline void vm_push_tp(GameScript *vm, unsigned t, int p)
{ LOM_VIEW_script_ops_g_899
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
{ LOM_VIEW_script_ops_g_938
    switch (p->tag & 0xff) {
    case 1: *oi = lom_cld(8, &(p->i)); return 1;
    case 2: *oi = p->i >> 8; return 1;
    case 4: *oi = (int)p->f; return 1;
    }
    return 0;
}
static inline int vmc_dec_int_v(ScriptValue p, int *oi)
{ LOM_VIEW_script_ops_g_947
    switch (p.tag & 0xff) {
    case 1: *oi = p.i; return 1;
    case 2: *oi = p.i >> 8; return 1;
    case 4: *oi = (int)p.f; return 1;
    }
    return 0;
}
static inline int vmc_decode_v(ScriptValue p, int *a, int *b, float *c)
{ LOM_VIEW_script_ops_g_956
    return script_value_decode(&p, a, b, c);
}
static inline int vmc_dec_int_tp(unsigned tag, int payload, int *oi)
{ LOM_VIEW_script_ops_g_960
    switch (tag & 0xff) {
    case 1: *oi = payload; return 1;
    case 2: *oi = payload >> 8; return 1;
    case 4: *oi = (int)*(float *)&payload; return 1;
    }
    return 0;
}
static inline ScriptDictEntry *vmc_find(GameScript *vm, ScriptDict *d, unsigned tag, int key)
{ LOM_VIEW_script_ops_g_969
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
extern int __fastcall vmc_41da00(GameScript *vm) __asm__("__ZN5ArmyR17army_reset_41da00Ev");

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
{ LOM_VIEW_script_ops_g_1147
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
{ LOM_VIEW_script_ops_g_1181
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
    int eqb(int x, int y) {  LOM_VIEW_script_ops_g_1418 short v = arr[x].b; return v == arr[y].b; }
    int eqc(int x, int y) {  LOM_VIEW_script_ops_g_1419 short v = arr[x].c; return v == arr[y].c; }
};
extern LoB region_map;
 
inline int same_region(unsigned f, int la, int le)
{ LOM_VIEW_script_ops_g_1424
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
    static void *operator new[](__SIZE_TYPE__ n) { LOM_VIEW_script_ops_g_1555 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) {  LOM_VIEW_script_ops_g_1556 eng_dbg_free(p, eng_dbg_file, 0x3fa, 0); }
};
#include "../records/TdAlloc.h"
#include "../../types/building_out.h"
extern unsigned unit_cost_proc;
extern int unit_cost_proc_payload;
int __cdecl unit_get_build_cost(int a, int b, EntId *e, Out5 *o);

#include "../../types/bldg_req.h"
#include "../records/MapQ.h"
#include "../records/PlQ.h"
struct EntC : Entity {
    int f441350(int def, int k, int *out, int mul);
    Entity *f43e7b0() __asm__("__ZN4Self17building_get_cityEv");
};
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
    static void *operator new[](__SIZE_TYPE__ n) { LOM_VIEW_script_ops_g_1672 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) {  LOM_VIEW_script_ops_g_1673 eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
};
#include "../records/ArmyRd.h"

#include "../../types/obj_slot16.h"
extern unsigned map_terrain_sprite_delta_proc;
extern int tsprite_delta_proc_data;

#include "../records/OgArmy.h"
extern Entity *g_5ae950;
extern char g_555978[];
void __cdecl f41d5f0(Entity *e, int field, GameScript *vm) __asm__("__Z20script_set_army_dataP6EntityiPc");
void __cdecl f41cff0(EngUnit *u, int what, GameScript *vm) __asm__("__Z2goP1AiP10GameScript");
void __cdecl f41dcc0(EngUnit *u, int idx, int what, GameScript *vm) __asm__("__Z2goP1AiiP10GameScript");
extern char g_555994[];
extern char msg_no_army[];
struct OgGS : GameState {
    void f44f2a0(int a, lom_iptr b, int c, int d, int e) __asm__("__ZN4Self19world_give_buildingEiPviii");
    void f44ecf0(int a, int b, int c, int d) __asm__("__ZN3GS69make_cityEiiii");
    void f44f230(int a, int b, int c) __asm__("__lom_abi_690d9573c1");
    void f451dc0(int a, int b, int c) __asm__("__lom_abi_9b0170d3d2");
    void f4511f0(int a, int b, int c, ScriptValue v) __asm__("__ZN7Q4511f022net_send_set_city_dataEiiiil");
    void f44f4a0(Entity *e) __asm__("__lom_abi_389f3b477a");
    void f440c00(int a, int b, ScriptValue v) __asm__("__lom_abi_a6e3a8c863");
    void f41c490(int id, int field, ScriptValue v) __asm__("__ZN4Q41c18army_data_set_sendEiiii");
    void f41ca40(int id, int b, int a, ScriptValue v) __asm__("__lom_abi_de055b8bab");
    void f41e200(int id, int idx) __asm__("__lom_abi_d28b19ca03");
    void f41e1b0(int id, int v) __asm__("__lom_abi_5db4ed0068");
    int f41e7f0(int id) __asm__("__ZN7Q41e7f014army_stop_sendEi");
    void f41ea40(int id) __asm__("__ZN3Q4114unit_kill_sendEi");
    void f41eb70(int a, int b) __asm__("__lom_abi_49c0969919");
    void f4223b0(int a, int b) __asm__("__lom_abi_3a83ddc5e4");
    void f44f1c0(int a, int b, int c, Entity *d, int e) __asm__("__ZN7Q44f1c026net_send_set_city_buildingEiiiii");
    void f44f1c0(int a, int b, int c, int d, int e) __asm__("__ZN7Q44f1c026net_send_set_city_buildingEiiiii");
};
extern char g_5559b0[];
extern char g_5559c8[];
extern char combat_attacker_army[], combat_defender_army[], g_5ab344[], g_5ab920[];
void __cdecl f41de50(Entity *e, int b, int a, GameScript *vm) __asm__("__Z20script_set_unit_dataP6EntityiiPc");
#define OG_POP_RAISE(vm, a) \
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
struct OgVM : GameScript {
    ScriptValue pop_raise_inline()
    { LOM_VIEW_script_ops_g_1739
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
extern char g_555be8[];
#include "../records/OgArmyK.h"
#include "../../types/ogformation.h"
#include "../records/OgFormTab.h"
extern OgFormTab g_5787b8;
extern char g_555c4c[];
extern "C" double atan2(double, double);
#pragma intrinsic(atan2)
extern double g_54d450;
#include "../records/OgUnitC.h"
#include "../records/OgK7C.h"
#include "../records/OgK3C.h"
extern char g_556838[];
#include "../records/OgMap.h"
typedef Rec400 OgRec400;

#define OG_PUSH_INT(vm, expr) \
    do { \
        int r_ = (expr); \
        VM_PUSH_LOCALVAL(vm, 1, r_); \
    } while (0)
extern int g_579084;
struct OgE32 {
    int w[8];
    OgE32() {  LOM_VIEW_script_ops_g_1779 g_579084 += 0x20; }
    ~OgE32() {  LOM_VIEW_script_ops_g_1780 g_579084 -= 0x20; }
};
#include "../records/OgM.h"
extern OgM g_5cd310;
extern char g_55655c[];

int __stdcall f413180(int a);
int __cdecl fetch_443ef0(GameScript *vm, OgM **out) __asm__("__Z29building_info_pop_lookup_argsP10GameScriptPl");
#define OG_FLD(p, off) (*(int *)((char *)(p) + (off)))
struct OgUk {
    char p00[0x1c]; int f1c; char p20[0x44 - 0x20]; int f44;
    int slot() {  LOM_VIEW_script_ops_g_1813 return ((f44 - 4) & 7) + f1c * 8; }
    void f420b80(int a, int b, int c, int d, int e, int f) __asm__("__ZN5ArmyW20army_order_long_moveEiiiiii");
};
struct __attribute__((aligned(8))) OgReq {
    int w[30];
    OgReq() { LOM_VIEW_script_ops_g_1818
        lom_cst(8, &(w[(2)]),  (-1)); lom_cst(8, &(w[(4)]),  (-1)); lom_cst(8, &(w[(6)]),  (-1)); lom_cst(8, &(w[(8)]),  (-1)); lom_cst(8, &(w[(10)]),  (-1)); lom_cst(8, &(w[(12)]),  (-1)); lom_cst(8, &(w[(14)]),  (-1));
        lom_cst(8, &(w[(16)]),  (-1)); lom_cst(8, &(w[(18)]),  (-1)); lom_cst(8, &(w[(20)]),  (-1)); lom_cst(8, &(w[(22)]),  (-1)); lom_cst(8, &(w[(24)]),  (-1)); lom_cst(8, &(w[(26)]),  (-1)); lom_cst(8, &(w[(28)]),  (-1));
    }
};
static_assert(__builtin_offsetof(OgReq, w[18]) == 72, "OgReq unit value, exe +0x24");
static_assert(__builtin_offsetof(OgReq, w[20]) == 80, "OgReq unit index, exe +0x28");
static_assert(__builtin_offsetof(OgReq, w[28]) == 112, "OgReq last slot, exe +0x38");
static_assert(sizeof(OgReq) == 120 && alignof(OgReq) == 8, "OgReq, exe size 0x3c");
#include "../records/OgUnitR.h"
extern OgM g_5cd31c;
extern char g_5565b4[];
#define OG_PUSH_FIXED(vm, expr) VM_PUSH_LOCALVAL(vm, 2, expr)
extern char g_5566cc[];
extern char g_55663c[];
extern char g_5566b8[];
extern char g_556724[];
#include "../records/OgB.h"
extern char g_556710[];
extern char g_5566f8[];
int __cdecl fetch_4409e0(GameScript *vm, OgB **out) __asm__("__Z11fetch_kind7P10GameScriptPP8EngKind7");
extern char g_555b78[];
int __cdecl fetch_4442d0(GameScript *vm, OgM **out) __asm__("__Z36building_requirement_pop_lookup_argsP10GameScriptPl");
extern double g_54d528;
static inline int og_dec_fixed(const ScriptValue *p, int *o)
{ LOM_VIEW_script_ops_g_1851
    switch (p->tag & 0xff) {
    case 1: *o = p->i << 8; return 1;
    case 2: *o = lom_cld(8, &(p->i)); return 1;
    case 4: *o = (int)(p->f * g_54d528); return 1;
    }
    return 0;
}
extern char g_5573b8[];
struct OgVU { void f4164e0(int a, int b) __asm__("__ZN5ArmyH16army_remove_slotEii"); };
extern OgVU *g_5869f4;
#include "../records/OgCF.h"
extern OgCF map_entity_table;
extern char g_557518[];
#include "../records/OgCity.h"
extern Entity *g_5ae94c;
void __cdecl f4505a0(Entity *e, int b, int a, GameScript *vm);
extern char g_5574a8[];
extern char g_5574d0[];
void __cdecl f450800(Entity *e, int b, int a, GameScript *vm) __asm__("__Z19city_set_data_fieldP4CityiiP10GameScript");
extern char g_5574f0[];
extern char g_5574d8[];
extern char g_556824[];
extern char g_55676c[];
extern char g_557540[];
#include "../records/OgX.h"
struct OgMp { void f4a0a00(int a, int b) __asm__("__ZN7T4a0a009fn_4a0a00Eii"); void f4a0a90(int a, int b) __asm__("__ZN7T4a0a909fn_4a0a90Eii"); void f4a0b20(int a, int b) __asm__("__ZN7T4a0b209fn_4a0b20Eii"); };
#define OG_MP ((OgMp *)&g_state.map)
extern char g_55cbac[];
#include "../records/OgMp2.h"
extern char g_55663c[];
extern char g_5567d8[];
struct __attribute__((aligned(8))) OgSim {
    char b[0x5e0];
    void f411610() __asm__("__ZN5ArmyCC1Ev");
    void f411910() __asm__("__ZN5ArmyCD1Ev");
    int f420970() __asm__("__ZN4Self27army_can_move_any_directionEv");
    void f4117f0(int a) __asm__("__ZN5ArmyH14army_tu_4117f0Ej");
    OgSim() {  LOM_VIEW_script_ops_g_1889 f411610(); }
    ~OgSim() {  LOM_VIEW_script_ops_g_1890 f411910(); }
char lom_gap_0[920]; };
#include "../records/OgUN.h"
#include "../records/OgBE.h"
extern void(__stdcall *g_54d0f8)(char *);
extern char g_556668[];
#include "../records/OgSp.h"
extern char g_556598[];
