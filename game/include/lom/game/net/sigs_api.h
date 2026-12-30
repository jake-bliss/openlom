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
#define LOM_GS_SET_ERROR_SYM __asm__("__ZN4G9Sx26script_raise_error_messageEPc")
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

struct G4dsNetBase {
    G4dsNetBase() __asm__("__ZN4G7NiC2Ev");                     
    ~G4dsNetBase() __asm__("__ZN4G7NiD2Ev"); virtual void scalar_dtor_slot(unsigned);            
};

struct G4dsSigs : G4dsNetBase {
    char data[0x390];
    char lom_gap_0[16]; int f394;                          
    G4dsSigs();                        
    ~G4dsSigs(); virtual void scalar_dtor_slot(unsigned);               
    virtual void v1();                 
    virtual int  v2(const char *s);    
    virtual void v3() __asm__("__ZN7G2dStub21army_stub_ret0_44b450Ei");
    virtual void v4() __asm__("__ZN7G2dStub21army_stub_ret0_44b450Ei");
    virtual void v5() __asm__("__ZN7G2dStub21army_stub_ret0_44b450Ei");
    virtual void v6() __asm__("__ZN6G10Nop11nop0_4f2c00Ev");
    virtual void v7();                 
    virtual void v8() __asm__("__ZN7G2dStub21army_stub_ret0_44b450Ei");
    virtual void v9() __asm__("__ZN7G2dStub21army_stub_ret0_44b450Ei");
    virtual void v10() __asm__("__ZN8G2dStub221army_stub_ret0_44b470Eii");
    virtual int  v11(int, int, int);   
    virtual void v12() __asm__("__ZN7J1Sigs27f470fe0Ev");
    virtual void v13() __asm__("__Z20army_stub_105_44b460v");
    virtual void v14() __asm__("__ZN6G10Nop11nop1_4f2be0Ei");
    virtual int  v15();                
    virtual int  v16() __asm__("__ZN7J1Sigs217sigs_session_openEv");                
    virtual int  v17();                
    virtual int  v18();                
    virtual int  v19();                
    virtual int  v20(int, int) __asm__("__ZN7J1Sigs225sigs_session_send_messageEPhi");        
    virtual int  v21(void *m) __asm__("__ZN7J1Sigs228sigs_session_receive_messageEPh");         
    void *del_dtor(int flags);         
    static void operator delete(void *p) { eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
extern G4dsSigs *sigs_session;             

struct SNet {
    char b000[0xcc];
    char cc;                           
    char pad1[3];
    int  d0;                           
    int  d4;                           
    char b8[8];
    char title[0x1d];                  
    char fd;                           
    char pad2[2];
    int  f100;                         
    char path[0x104];                  
    char b208[0x2c4 - 0x208];
    int  f2c4;                         
    char b2c8[0x36c - 0x2c8];
    int  f36c;                         
    char b370[0x380 - 0x370];
    int  f380;                         
    int  f384;                         
    int  f388;                         
    int  f390;                         
    int  f394;                         
    int  checkport(int n) __asm__("__ZN7J1Sigs27f46fe60Ei");             
};
extern SNet *network_session;                 

struct G4dsSigs2 : G4dsNetBase {
    char data[0x3cc - 4];
    char lom_gap_0[16]; int a3cc[8];                       
    int a3ec[8];                       
    G4dsSigs2();                       
    ~G4dsSigs2(); virtual void scalar_dtor_slot(unsigned);              
    virtual void w1(void *) __asm__("__ZN7J1Sigs228snet_session_destroy_libraryEv");           
    virtual int  w2(const char *);     
    virtual int  w3(int index) __asm__("__ZN7J1Sigs229snet_session_join_listed_gameEi");        
    virtual int  w4(const char *);     
    virtual int  w5(void *) __asm__("__ZN7J1Sigs27f46ff80Ei");           
    virtual void w6() __asm__("__ZN7J1Sigs228snet_session_refresh_playersEv");                 
    void join(const char *s) __asm__("__ZN7J1Sigs27f46fc50EPKc");          
    void start(int n);                 
    void *del_dtor2(int flags);        
    static void operator delete(void *p) { eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};

struct G4dsSet { int a, b, mask, qty; };
struct G4dsBlk16 { int a, b, c, d; };   
struct G4dsSpot {
    int x, y, w, h;                    
    int mask;                          
    int flags;                         
    int maxqty;                        
    int r0, r1, r2, qty;               
    int f2c;                           
};
struct G4dsCtn {
    char p00[4];
    G4dsSpot *items;                   
    int f08;                           
    int count;                         
    char p10[8];                       
    char lom_gap_0[8]; int f18;                           
    lom_iptr f1c;                           
    char p20[8];                       
    char lom_gap_1[8]; int rect[4];                       
    int f38;                           
    int offx;                          
    int offy;                          
    unsigned char f44;                 
    char pad45[3];
    int f48;                           
    int  hit(int x, int y);            
    int  setqty(G4dsSet *v, int spot);     
    int  setdata(G4dsSet *v, int spot);    
    int  useitem(G4dsSet *v, int spot, int n);   
    void execrc(int *r, int val, int sel);       
    int  accepts(int index, int *p);   
    int  compact();                    
    void mark(int m);                  
    int  active_bits();                
    int  moveqty(int a, int b);        
    int  swapspots(int a, int b);      
    static int chkprop(int a) __asm__("__Z1fi");         
    int  setprop(int a, int index, GameScript *vm);    
    int  getprop(int a, int index, GameScript *vm);    
};

extern int g_5831d8;       
extern int g_5831e0;       
extern int g_5831e4;       
extern char g_5cd358[];    
extern char g4ds_str_55795c[];   
extern char g4ds_str_557984[];   
extern int modem_device_index;       
extern int g_58325c;       
extern int net_send_sequence_by_player[];     
struct CSigsPlayer { char name[0x28]; };
extern CSigsPlayer g_583138[];   
extern int g_557a78;       
extern char net_multiplayer_options[];    
extern void *save_version;     
extern int net_multiplayer_flag;       
extern void *g_584d54;     
extern int net_close_wait_dialog_proc_value[];     
extern void *g_5a9e04;     
extern int container_drag_state;       
extern int container_drag_current_x;       
extern int container_drag_press_x;       
extern int container_drag_current_y;       
extern int container_drag_press_y;       
extern int g_583128;       
extern int container_drag_press_time;       
extern "C" void g4ds_swap(int *, int *) __asm__("__Z1fPiS_");    
struct G4dsEvt { void show(int, int, int); };   
#include "../../types/g4dsqevt.h"      

extern "C" int __stdcall g4ds_api_create_game(char *title, int a2, int a3, int a4,
                                               int a5, int a6, int a7, char *path,
                                               const char *name, int *handle) __asm__("_lom_native_SNet101");    
extern "C" int __stdcall g4ds_api_enum_sessions(void *cb) __asm__("_lom_native_SNet103");                      
extern "C" int __stdcall g4ds_api_join_game(int a1, int a2, const char *pw,
                                             char *path, const char *name,
                                             int *handle);                       
extern "C" int __stdcall g4ds_api_join_game2(int a1, int a2, char *pw,
                                              char *path, const char *name,
                                              int *handle);                      
extern "C" void __stdcall g4ds_api_snet_destroy(void) __asm__("_lom_native_SNet102");                           
extern "C" int __stdcall g4ds_api_set_cb(int id, void *fn);                     
extern "C" char *g4ds_strncpy(char *dst, const char *src, unsigned n) __asm__("_lom_crt_strncpy");           

struct G4dsPre { int m() __asm__("__Z19net_checksum_stringv"); };         
#include "../records/G4dsMgr.h"     
struct G4dsSess { int m7dd0(); void m8b80(); void dtor2(const char *, int, int); };   
extern char g_579274[];              
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);   
extern GameScript *game_script_vm;         
