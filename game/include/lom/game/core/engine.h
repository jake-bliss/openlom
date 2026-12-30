#pragma once
#include "script_values.h"

#include "../records/EntityClass.h"

struct Entity;
struct Map;
struct GameState;

#include "../../types/entity.h"

#include "../records/PathMark.h"

#include "../../types/aux_base.h"

struct ArmyUnit;
struct BldgUnit;
struct EntityTable {
    char p00[4];
    char lom_gap_0[4]; int no_sort;                                 
    Entity **slots;                              
    Entity **sorted;                             
    int cap;                                     
    char lom_gap_1[4]; int sorted_count;                            
    char lom_gap_2[4]; int max_used;                                
    AuxBase *aux;                                
    char p20[4];
    char lom_gap_3[4]; int first_dynamic;                           
    char lom_gap_4[4];

    Entity *get(int id);                         
    ArmyUnit *get_army(int id) __asm__("__ZN11EntityTable3getEi");
    BldgUnit *get_bldg(int id) __asm__("__ZN11EntityTable3getEi");
    int insert(EntityBase *e) __asm__("__ZN11EntityTable6insertEP6Entity");                       
    int build_sorted_a();                        
    int build_sorted_b();                        
    int find_by_xy(int x, int y);                
    int find_at(int x, int y, int skip) __asm__("__ZN4Self21entity_table_hit_testEiii");         
    void notify_all();                           
    void clear();                                
    int save(void *fp);                          
    void clear_flag_bit();                       
    void shift_all(int dx, int dy);              
    Entity *find_transient(int a, int b);        
    void drop_transients(int a);                 
    void entity_table_insert_reserved() __asm__("__ZN7T4fbad028entity_table_insert_reservedEv");
    void table_expire_by_key(int) __asm__("__ZN1T19table_expire_by_keyEi");
};

#include "../../types/cell.h"

#include "../../types/loc.h"

#include "../../types/tile_defs.h"

#define LOM_MAP_LOC_X LOM_VIEW_core_engine_131
#define LOM_MAP_LOC_Y LOM_VIEW_core_engine_132
#define LOM_MAP_LOAD_BUF_SYM __asm__("__ZN5G7Map14map_read_cellsEPii")
#define LOM_MAP_UPDATE_VIS_SYM __asm__("__ZN7M4a8c4018core_helper_4a8c40EiiP8Ob4a8c40")
#define LOM_MAP_4A5CB0_SYM __asm__("__ZN5Mp4a515map_set_terrainEiii")
#include "../../types/map.h"

#include "../../types/res_mgr.h"

struct LocObs {
    void fn_4c5ef0(int w, int h) __asm__("__ZN4G9Tm16region_map_allocEii");                
};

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
void *__stdcall eng_dbg_alloc(int, const char *, int, int) __asm__("_lom_storm_SMemAlloc");
int __cdecl eng_fwrite(const void *p, int size, int n, void *fp) __asm__("_lom_crt_fwrite");    
int __cdecl eng_fread(void *p, int size, int n, void *fp) __asm__("_lom_crt_fread");           
void __cdecl eng_free(void *p) __asm__("_fclose");                  
void __cdecl eng_qsort(void *base, int n, int size, int (__cdecl *cmp)(const void *, const void *)) __asm__("_lom_crt_qsort");    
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
    char lom_gap_0[4]; union { int f08; float f08f; }; char lom_gap_0a[4]; int  f0c; char lom_gap_0b[4]; int  f10;
    Map *get_map() __asm__("__ZN4G9Ct7map_getEv");
    void g(void *) __asm__("__lom_abi_b167dd2d05");
    char lom_gap_1[20]; int loc1c;
    char lom_gap_2[4]; char p20[0x2c - 0x20];
    char lom_gap_3[12]; Obj6 *spr;
    Holder6();
    int rd(void *fp);
    void init() __asm__("__ZN5G10Rt16obj_reset_4f5960Ev");
    void vslot7_direct() __asm__("__ZN7Holder66vslot7Ev");
    ~Holder6(); virtual void scalar_dtor_slot(unsigned);
    virtual void vslot1() __asm__("__ZN7Holder66vslot1Eii");
    virtual void vslot2() __asm__("__ZN7Holder66vslot2Eii");
    virtual void vslot3() __asm__("__ZN5ArmyC6vslot3EPi");
    virtual void vslot4() __asm__("__ZN7Holder66vslot4Elii");
    virtual void vslot5() __asm__("__ZN5ArmyC6vslot5Eiii");
    virtual void vslot6() __asm__("__ZN5ArmyC6vslot6Ei");
    virtual void vslot7();
    virtual void vslot8() __asm__("__ZN5ArmyC6vslot8EPv");
    virtual void vslot9() __asm__("__ZN5ArmyC6vslot9EPv");
    virtual void vslot10() __asm__("__ZN7Holder67vslot10El");
    virtual void vslot11() __asm__("__ZN5ArmyC7vslot11Ev");
    virtual void vslot12() __asm__("__ZN7Holder67vslot12Eii");
    virtual void vslot13() __asm__("__ZN5ArmyC7vslot13Ei");
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16() __asm__("__ZN7Holder67vslot16EPi");
    virtual void vslot17() __asm__("__ZN5ArmyC7vslot17EP2Dc");
    virtual void vslot18() __asm__("__ZN5ArmyC7vslot18EPi");
    virtual void vslot19();
    static void *operator new(__SIZE_TYPE__ n) { LOM_VIEW_core_engine_304 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) {  LOM_VIEW_core_engine_305 eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};

#include "../records/SlotM6.h"

#include "../records/MemA_2.h"

#include "../../types/army.h"

struct BldgC : Holder6 {
    char p30[0x40 - 0x30];
    char lom_gap_0[16]; int f40;
    char lom_gap_1[4]; int f44;
    Obj6 *o48;
    int f4c;
    char lom_gap_2[4]; char p50[0x54 - 0x50];
    char lom_gap_3[4]; short s54;
    short s56;
    char lom_gap_4[4]; int f58;
    char lom_gap_5[4]; int f5c;
    char lom_gap_6[4]; char p60[0x64 - 0x60];
    char lom_gap_7[4]; int f64;
    char lom_gap_8[4]; char p68[0x78 - 0x68];
    char lom_gap_9[16]; int f78;
    char lom_gap_10[4]; int f7c;
    char lom_gap_11[4]; int f80;
    char lom_gap_12[4]; char p84[0x90 - 0x84];
    char lom_gap_13[12]; int f90;
    void m43bac0(int *p) __asm__("__ZN4Self14bldg_tu_43bac0EP5Blk44");
    int read(void *fp);
    void m43bdc0() __asm__("__ZN5BldgC7vslot11Ev");
    BldgC();
    BldgC(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
    ~BldgC(); virtual void scalar_dtor_slot(unsigned);
    BldgC &operator=(const BldgC &o);
    void init();
};

#include "../../types/rec5c.h"

struct D4ad260 {
    int a() __asm__("__ZN7T4af14021missile_type_load_impEv");
    int b() __asm__("__ZN7T4af1b014cls9_tu_4af1b0Ev");
    int c() __asm__("__ZN7T4af22014cls9_tu_4af220Ev");
};

struct Cls9 : Holder6 {
    D4ad260 *d() __asm__("__ZN7T4ad0d016missile_get_typeEv");
    void s1(int) __asm__("__ZN7Q4f5a909fn_4f5a90Ei");
    void s2(int) __asm__("__ZN7A4ad0e014cls9_tu_4ad0e0Ei");
    void s3(int) __asm__("__ZN3C9X14cls9_tu_4ad1a0Ei");
    void vslot11() __asm__("__ZN4Cls97vslot11Ev");
    unsigned flags;
    char pad_a[136 - 100];
    union {
        S5c f44;
        struct { char pad_r[172 - 136]; float radius; char pad_m[180 - 176]; unsigned mode; };
    };
    int t;
    float px, py, pz;
    float vx, vy, vz;
    float ax, ay, az;
    char pc8[4];
    float cx, cy, cz;
    int blocked;
    int dz;
    char pe0[296 - 292];
    Obj6 *oe4;
    Obj6 *oe8;
    char pec[320 - 312];
    float h0;
    char pad_c[368 - 324];
    float h1;
    char pad_d[404 - 372];
    int steps;
    void f4adce0() __asm__("__ZN4I3Mv14cls9_tu_4adce0Ev");
    void f4adb70() __asm__("__ZN4Cls99cls9_stepEv");
    int land(int ix, int iy, unsigned *fwp) __asm__("__ZN2M94landEiiPj");
    void vslot7();
    Cls9();
    Cls9(const S5c *src);
    ~Cls9(); virtual void scalar_dtor_slot(unsigned);
    void init();
    void init2();
};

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
    { LOM_VIEW_core_engine_476
        if (p)
            eng_dbg_free(p, eng_dbg_file, 0x3f6, 0);
    }
};
#include "../records/Cls50.h"

#pragma once

#define LOM_GS_REPORT_SYM __asm__("__ZN4E3Gs27script_report_current_errorEv")
#define LOM_GS_SET_ERROR_SYM __asm__("__ZN4G9Sx26script_raise_error_messageEPc")
#define LOM_GS_EXEC_VALUE_SYM __asm__("__ZN10GameScript13exec_value_svE11ScriptValue")
#define LOM_GS_THROW_VIEW LOM_VIEW_core_engine_622
#define LOM_GS_POP_VIEW LOM_VIEW_core_engine_630
#include "../../types/script.h"

typedef void (__cdecl *ScriptOp)(GameScript *vm);

inline void vm_push_valarg(GameScript *vm, ScriptValue v)
{ LOM_VIEW_core_engine_739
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
{ LOM_VIEW_core_engine_750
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
{ LOM_VIEW_core_engine_764
    switch (v.tag & 0xff) {
    case 1: *out = v.i; return 1;
    case 2: *out = v.i * (1.0 / 256.0); return 1;
    case 4: *out = v.f; return 1;
    }
    return 0;
}
static inline int vm_decode_all3(const ScriptValue *p, int *oi, int *of, float *ff)
{ LOM_VIEW_core_engine_773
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
{ LOM_VIEW_core_engine_794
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
{ LOM_VIEW_core_engine_815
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
{ LOM_VIEW_core_engine_866
    switch (v.tag & 0xff) {
    case 1: *o = lom_cld(8, &(v.i)); return 1;
    case 2: *o = v.i >> 8; return 1;
    case 4: *o = (int)v.f; return 1;
    }
    return 0;
}

static inline void vm_push_tp(GameScript *vm, unsigned t, int p)
{ LOM_VIEW_core_engine_898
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
void __stdcall script_dbg_free(void *p, const char *file, int line, int z);      

static inline int vmc_dec_int(const ScriptValue *p, int *oi)
{ LOM_VIEW_core_engine_937
    switch (p->tag & 0xff) {
    case 1: *oi = lom_cld(8, &(p->i)); return 1;
    case 2: *oi = p->i >> 8; return 1;
    case 4: *oi = (int)p->f; return 1;
    }
    return 0;
}
static inline int vmc_dec_int_v(ScriptValue p, int *oi)
{ LOM_VIEW_core_engine_946
    switch (p.tag & 0xff) {
    case 1: *oi = p.i; return 1;
    case 2: *oi = p.i >> 8; return 1;
    case 4: *oi = (int)p.f; return 1;
    }
    return 0;
}
static inline int vmc_decode_v(ScriptValue p, int *a, int *b, float *c)
{ LOM_VIEW_core_engine_955
    return script_value_decode(&p, a, b, c);
}
static inline int vmc_dec_int_tp(unsigned tag, int payload, int *oi)
{ LOM_VIEW_core_engine_959
    switch (tag & 0xff) {
    case 1: *oi = payload; return 1;
    case 2: *oi = payload >> 8; return 1;
    case 4: *oi = (int)*(float *)&payload; return 1;
    }
    return 0;
}
static inline ScriptDictEntry *vmc_find(GameScript *vm, ScriptDict *d, unsigned tag, int key)
{ LOM_VIEW_core_engine_968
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
int __cdecl c3_sprintf(char *buf, const char *fmt, ...) __asm__("_sprintf");     
char * __fastcall c3_val_text(GameScript *vm, int edx_unused, unsigned tag, lom_svpay payload, int z);    
#define vm_push_value vm_push_valarg
#define vm_decode vm_decode_all3
#define vm_decode_t vm_decode_tagpayload
#define vm_decode_if vm_decode_int_float

#pragma intrinsic(strcmp, strcpy, strlen)

static inline void opsa_push_float(GameScript *vm, float f)
{ LOM_VIEW_core_engine_1146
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
{ LOM_VIEW_core_engine_1180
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
struct K31Map : Map {
    void f4a6600(float *out, int x, int y) __asm__("__ZN4MapV9fn_4a6600EPfii");
    void f4a6700(float *out, int x, int y, Entity *e) __asm__("__ZN4MapW9fn_4a6700EPfiiPv");
};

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
struct LoB {
    R6 *arr;
    char p04[8];
    int n;
    char lom_gap_0[4]; char p10[0x1b8 - 0x10];
    char lom_gap_1[24]; int ready;
    void region_map_label_connectivity() __asm__("__ZN4G9Tm29region_map_label_connectivityEv");
    int map_same_region(int a, int b) __asm__("__ZN4G7Tb15map_same_regionEii");
    int eqb(int x, int y) {  LOM_VIEW_core_engine_1417 short v = arr[x].b; return v == arr[y].b; }
    int eqc(int x, int y) {  LOM_VIEW_core_engine_1418 short v = arr[x].c; return v == arr[y].c; }
};
extern LoB region_map;
 
inline int same_region(unsigned f, int la, int le)
{ LOM_VIEW_core_engine_1423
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
struct Cls8 : Holder6 {
    unsigned flags;
    char pad_a[136 - 100];
    int f44, f48, f4c, f50, f54;
    char pad_b[4];
    Cls8();
    void set_flag2(int) __asm__("__ZN1C14cls8_set_flag2Ei");
    void f4f5a90(int) __asm__("__ZN7Q4f5a909fn_4f5a90Ei");
    void f4f5b30(int) __asm__("__ZN6Holder1fEi$51f95caa");
    void f4f5b70(int) __asm__("__ZN6Holder1fEi$147de341");
};

#include "../records/ResMgrB9.h"
extern ResMgrB9 g_584ae8;

#include "../../types/player43c.h"
#include "../records/GameStateB9.h"

Entity *__cdecl f47cbd0() __asm__("__Z19follower_pool_allocv");

#include "../records/TableB9.h"
extern char combat_attacker_unit_outcomes[0xb4];
extern char combat_defender_unit_outcomes[0xb4];

struct MapB9 : Map {
    int map_loc_occupied_by_army(int loc) __asm__("__ZN4G9Ct24map_loc_occupied_by_armyEi");
    int near_free(int from, unsigned mask);
};
struct SlotQ {
    int f521fc0() __asm__("__ZN5G11Sq21unit_total_hit_pointsEv");
    int unit_get_special_effect(int) __asm__("__ZN5G12Sl23unit_get_special_effectEi");
    void unit_set_special_effect(int, int) __asm__("__ZN5G12Sl23unit_set_special_effectEii");
    void f522000(int *, int *) __asm__("__ZN5G11Sq27unit_get_hit_points_and_maxEPiS0_");
    void f527d00(int, lom_iptr) __asm__("__ZN4Self13unit_set_dataEiPi");
    void unit_get_attr_total(lom_iptr, int *) __asm__("__ZN5G12Sl19unit_get_attr_totalElPi");
    int f528320(int) __asm__("__ZN4D2Sy13sl_distributeEi");
    void * f529180() __asm__("__ZN5G12Sl7f529180Ev");
};
#include "../records/VmQ.h"
extern int generic_event_proc;
extern int g_5a7d88;
extern int g_5aa18c;
int __cdecl f504f00(int, int) __asm__("_game_rand_range");
#include "../records/BldB9.h"
extern int political_attitude_change_proc;
extern int political_attitude_change_proc_value;
#include "../records/OwnQ.h"
struct EntR : Entity { int f522870() __asm__("__ZN5G11Sc16army_total_levelEv"); void army_restore_from_prisoner() __asm__("__ZN5G8Ent26army_restore_from_prisonerEv"); void f41e170(int) __asm__("__ZN4Self22army_remove_units_maskEi"); };
#include "../records/TdB9.h"
extern "C" __declspec(dllimport) void __stdcall h54d0f8(const char *);
int __cdecl h53a110(void);
extern int g_55c9a0[];
extern int g_55c9c0[];
extern char g_55cb54[];
extern float g_54da84;
struct MapT : Map {
    float f4a5210(int x, int y) __asm__("__ZN1S1fEii$eabe2646");
    int f4a5cb0(int x, int y, int v) __asm__("__ZN5Mp4a515map_set_terrainEiii");
    int map_fit_terrain_to_elevation(int x, int y);
};
struct EntQ : Entity { int f43de80(int k) __asm__("__ZN4Self31building_find_child_of_type_altEi"); };
extern int g_557310[3];
struct CityQ : City {
    int f44ede0(void **out, int a, int c, int pl) __asm__("__ZN7T44ede024city_check_building_costEPP5Rec44iii");
    void city_enum_possible_buildings(GameScript *vm, unsigned tag, lom_svpay payload);
    int city_set_building_level(lom_iptr k, int a, int b);
};
#include "../../types/bldg_rec17.h"
#include "../records/BldSite.h"
struct BldE {
    int f43eff0(int, int, int, int, int) __asm__("__ZN2BX29building_construct_or_upgradeEiiiii");
};
struct Elem10 {
    int a, b, c, d;
    Elem10();
    ~Elem10();
    static void *operator new[](__SIZE_TYPE__ n) { LOM_VIEW_core_engine_1554 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) {  LOM_VIEW_core_engine_1555 eng_dbg_free(p, eng_dbg_file, 0x3fa, 0); }
};
#include "../records/TdAlloc.h"
#include "../../types/building_out.h"
extern unsigned unit_cost_proc;
extern int unit_cost_proc_payload;
int __cdecl unit_get_build_cost(int a, int b, EntId *e, Out5 *o);

#include "../../types/bldg_req.h"
struct MapQ : Map {
    int f4a8430(int loc) __asm__("__ZN5MapB316map_loc_has_siteEi");
    int f4a6f60(int from, unsigned mask) __asm__("__ZN7M4a6f6020map_nearest_free_locEii");
};
struct PlQ {
    void f4bfd70(int *amt) __asm__("__ZN7T4bfd7022player_spend_initiatesEPi");
};
struct EntC : Entity {
    int f441350(int def, int k, int *out, int mul) __asm__("__ZN4Self24building_check_hire_costEiiPii");
    Entity *f43e7b0() __asm__("__ZN4Self17building_get_cityEv");
};
struct ArmyQ {
    void f411760() __asm__("__ZN5ArmyH14army_tu_411760Ev");
};
struct SlotR {
    void unit_slot_init(int a, int b) __asm__("__ZN5G12Sl14unit_slot_initEij");
};
#include "../records/ArmyG.h"
#include "../records/GsQ_3.h"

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
    static void *operator new[](__SIZE_TYPE__ n) { LOM_VIEW_core_engine_1671 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) {  LOM_VIEW_core_engine_1672 eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
};
#include "../records/ArmyRd.h"

#include "../../types/obj_slot16.h"
extern unsigned map_terrain_sprite_delta_proc;
extern int tsprite_delta_proc_data;
