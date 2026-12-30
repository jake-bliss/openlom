#pragma once
#include "../../types/sound_manager.h"
#include "../core/script_values.h"
#pragma once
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
{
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
#include "../records/W2c1VM.h"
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
{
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
 
#include "../records/W2c2VM.h"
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
#include "../records/W2c3VM.h"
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
{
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
#include "../records/W2c4VM.h"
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
{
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

#pragma once
#include "../records/W2d1VM.h"
#include "../records/B498770.h"
#include "../records/B40f1c0.h"
#include "../records/B453320.h"
static inline int W2d1ClrErr(GameScript *vm)
{
    int e = vm->error_code;
    vm->error_code = 0;
    vm->error_aux = 0;
    return e;
}
#include "../records/B4bc970.h"
extern char g_55d814[];
extern int g_5af138;
extern int g_5af13c;
#include "../records/B4c5ca0.h"
#include "../records/B4c5e90.h"
#include "../records/B524300.h"
extern char g_574110[];
extern char g_5cd2ec[];
#include "../records/B4abe80.h"
#include "../records/B4c1b40.h"
extern char g_55d92c[];
void __cdecl f432b30(int id, int *a, int *b, int *c, int *d);
#include "../records/B404e30.h"
#include "../records/B47ffc0.h"
#include "../records/B42aec0.h"
extern char g_5557a0[];
extern char g_5739f8[];
extern char g_5739d8[];
#include "../records/B50a520.h"
static inline int w2d1_decf(const ScriptValue *p, float *o)
{
    switch (p->tag & 0xff) {
    case 1: *o = (float)p->i; return 1;
    case 2: *o = (float)(p->i * (1.0 / 256.0)); return 1;
    case 4: *(int *)o = lom_cld(8, &(p->i)); return 1;
    }
    return 0;
}
#include "../records/B469d30.h"
int __cdecl f4906d0(GameScript *vm, char **out);
#include "../records/B48d810.h"
extern char g_55c468[];
#include "../records/B42f430.h"
#include "../records/B50a4b0.h"
extern char g_573934[];
extern char g_573914[];
#include "../records/B5080d0.h"
#include "../records/B4d6220.h"
extern char g_574148[];
int __cdecl f432ae0(int a, int b, int c, int d);

#pragma once
#include "../records/B462e10.h"
#include "../records/B4050e0_d2.h"
#include "../records/B4bddd0_d2.h"
extern char msg_invalid_parameters[];
#include "../records/B407270_d2.h"
#include "../records/B4348c0_d2.h"
#include "../records/B493330_d2.h"
#include "../records/B4988d0_d2.h"
#include "../records/B424750_d2.h"
extern char g_572660[];
extern char g_57264c[];
extern char g_57262c[];
#include "../records/B4bd5b0_d2.h"
extern char g_55d854[];
extern char g_55d864[];
#include "../records/B498720_d2.h"
#include "../records/B456330_d2.h"
#include "../records/B459c40_d2.h"
#include "../records/B492910_d2.h"
extern char g_57289c[];
#include "../records/B474ee0_d2.h"
#include "../records/B498cb0_d2.h"
#include "../records/B51fe50_d2.h"
extern char g_573e68[];
extern char g_573f6c[];
#include "../records/B4bef40_d2.h"
extern char msg_getplayerintelinfo_no_me[];
extern char msg_no_you_player[];
extern int g_587878;
extern int g_587874;
#include "../records/B51ab90_d2.h"
#include "../records/B508a00_d2.h"
#include "../records/B492db0_d2.h"
extern char g_572850[];
extern char g_579274[];
#include "../records/B49f300_d2.h"
#include "../records/B4061f0_d2.h"
extern int highlight_colors[];
extern char g_5743b8[];
#include "../records/B507a90_d2.h"
#include "../../types/s469ae0_d2.h"
#include "../records/B469ae0_d2.h"
#include "../records/B492030_d2.h"

#pragma once
#include "../records/B4a0c00.h"
#include "../records/B4a44f0.h"
#include "../records/B4051f0.h"
#include "../records/B4abdc0.h"
extern int g_5ae95c;
#include "../records/B434920.h"
#include "../records/B410d30.h"
#include "../records/B44c0c0.h"
#include "../records/B437380.h"
extern char g_5ccedc[];
#include "../records/B4e74a0.h"
#include "../records/B4bebc0.h"
#include "../records/B42f3c0.h"
extern char g_5adc50[];
extern char g_555f08[];
extern char g_555f20[];
#include "../records/B42f480.h"
#include "../records/B456370.h"
#include "../records/B480010.h"
#include "../records/B493300.h"
extern char g_5728bc[];
extern int highlight_colors[];
extern char g_5743b8[];
#include "../records/B51fe20.h"
extern char g_573f6c[];
extern char g_573f54[];
#include "../records/B473a40.h"
#include "../records/B4928b0.h"
extern char g_55c598[];
#include "../records/B4932d0.h"
extern char g_5728a4[];
#include "../records/B498aa0.h"
extern char msg_no_player[];
extern char g_55c71c[];
#include "../records/B437310.h"
#include "../records/B493390.h"
#include "../records/B455210.h"
extern char g_55c87c[];
extern char g_55c860[];
extern char g_55c840[];

#pragma once
#include "../records/B512300.h"
#include "../records/B449ab0.h"
extern char g_55da60[];
#include "../records/B4c5ec0.h"
extern char player_table[];
extern char g_573e30[];
#include "../records/B51c960.h"
#include "../records/B410cf0.h"
int __cdecl h453190_d4(void *, int *);

#include "../records/B4298a0.h"
#include "../records/B508190.h"
#include "../records/B505d00.h"
#include "../records/B47fe80.h"
#include "../records/B455270.h"
#include "../records/B47ff70.h"
extern int g_5787d8, g_5787e0, g_5787e4;
extern int g_5787e8, g_5787f0, g_5787f4;
#include "../records/B4ee920.h"
extern char g_573e0c[], g_573df4[];
#include "../records/B51c940.h"
int __cdecl f4bdce0(GameScript *vm, int *o);
#include "../records/B4bde00.h"
extern char msg_invalid_parameters[];
int __cdecl f41be40(GameScript *vm, int *o);
int __cdecl f45a100(int c, int b, int a, int d);
#include "../../types/r4p4_records.h"
#include "../records/B476010.h"
extern char g_5a79f0[];
#include "../records/B4ed0d0.h"
#include "../records/B49f410.h"

extern char g_57398c[];
extern char g_55c958[], g_55c948[];
#include "../records/B4be000.h"
#include "../records/B4c3280.h"
#include "../records/B50a430.h"
extern char g_5739bc[], g_57399c[];
#include "../records/B47fed0.h"
extern char g_55b498[], g_55b488[];

#pragma once
#pragma once
extern char g_5adc50[];
#include "../records/B42e5a0.h"
#include "../records/B42f120.h"
#include "../records/B4245a0.h"
extern char g_572a24[];
extern char g_5ae958[];

#include "../records/B406c00.h"
#include "../records/B406d30.h"
#include "../records/B406e10.h"
#include "../records/B406ee0.h"
#include "../records/B406fc0.h"
#include "../records/B407160.h"
#include "../records/B4066e0.h"
#include "../records/B406a80.h"
#include "../records/B406050.h"
#include "../records/B409550.h"

extern char g_555710[];
#include "../records/B406810.h"
#include "../records/B406510.h"
#include "../records/B4052d0.h"
#include "../records/B40a0e0.h"
extern char g_5aeed0[];
#include "../records/B40f220.h"
#include "../records/B4235e0.h"
#include "../records/B4237d0.h"
extern char g_5cd340[];
#include "../records/B427c20.h"
extern char g_555dcc[];
#include "../records/B435890.h"
#include "../records/B435b70.h"
#include "../records/B436bd0.h"
#include "../records/B435e80.h"
#include "../records/B433690.h"
#include "../records/B435010.h"
#include "../records/B435670.h"
#include "../records/B435770.h"
#include "../records/B44c510.h"
#include "../records/B44c630.h"
#include "../records/B44c7d0.h"
#include "../records/B448f50.h"
#include "../records/B455f70.h"
extern double g_54d4b8;
static inline int w3a1_dec_fixed_v(ScriptValue p, int *o)
{
    switch (p.tag & 0xff) {
    case 1: *o = p.i << 8; return 1;
    case 2: *o = p.i; return 1;
    case 4: *o = (int)(p.f * g_54d4b8); return 1;
    }
    return 0;
}

#pragma once
#include "../records/B4c9930.h"
#include "../records/B453ac0_2.h"
#include "../records/B487220.h"
#include "../records/B47af50.h"
#include "../records/B483d30.h"
extern int g_5863b4;
#include "../records/B478c00.h"
extern int g_5867a4;
extern int g_5867a8;
extern int g_5867b4;
extern int g_586774;
extern int g_586778;
#include "../../types/w3a2sndvt.h"
#include "../records/B478c00r.h"
#include "../records/B481820.h"
#include "../records/B482230.h"
#include "../records/B482af0.h"
#include "../records/B483120.h"
#include "../records/B485670.h"
#include "../records/B486c50.h"
#include "../records/B4794b0.h"
#include "../records/B478a70.h"
#include "../records/B47a8b0.h"
#include "../records/B47b7b0.h"
extern char g_5aa08c[];
#include "../records/B4727b0.h"
extern char g_5a9e04[];
extern int g_5878ac;
extern int g_5878b0;
extern int g_5878bc;
extern int g_5878c0;
extern char g_573ba0[];
#include "../records/B4750b0.h"
#include "../records/B473790.h"
#include "../records/B4806b0.h"
extern char g_5729d0[];
#include "../records/B468410.h"
#include "../records/B468320.h"
#include "../records/B457b60.h"
extern char g_579458[];
#include "../records/B45a410.h"
#include "../records/B45a830.h"
#include "../records/B45a620.h"
#include "../records/B45aa30.h"
extern char g_55b4a8[];
#include "../records/B480130.h"

#pragma once
#include "../records/B487ed0.h"
#include "../records/B48a1b0.h"
#include "../records/B4b40b0.h"
#include "../records/B4b6200.h"
#include "../records/B4c4060.h"
#include "../records/B4c0780.h"
#include "../records/B4a2c40_2.h"
#include "../records/B4b30e0.h"
#include "../records/B4b28b0.h"
extern int g_5aa710;
#include "../records/B4a4100.h"
#include "../records/B4c9990.h"
#include "../records/B4a0ca0.h"
#include "../records/B491cd0.h"
#include "../records/B4aba70.h"
#include "../records/B4abec0.h"
#include "../records/B4bb7b0.h"
extern char g_55d75c[];
#include "../records/B4bbb70.h"
#include "../records/B4c5f90.h"
#include "../records/B498900.h"
#include "../../types/w3a3pad15e0.h"
#include "../records/W3a3PlayerRec.h"
#include "../../types/w3a3memstat.h"
extern W3a3MemStat g_55e7f0[39];
extern W3a3MemStat g_55e928[39];
extern char g_5725ec[], g_55e144[], g_55e14c[], g_55e154[], g_5725dc[], g_5725d0[], g_5725c8[], g_55e0fc[], g_55de90[], g_5725b8[];
extern int g_58787c;
#include "../records/B491ef0.h"
extern char g_5727b4[], g_572798[];
#include "../records/B492940.h"
#include "../records/B492b30.h"
#include "../records/B493420.h"

#pragma once
#include "../records/B5000f0.h"
#include "../records/B504ce0.h"
#include "../records/B519a10.h"
#include "../records/B519b30.h"
extern char smk_player[];
#include "../records/B531030.h"
#include "../records/B505110.h"
#include "../records/B506010.h"
#include "../records/B5116b0.h"
extern char g_573bc4[];
#include "../records/B51b5d0.h"
#include "../records/B4e3a70.h"
#include "../records/B530250.h"
#include "../records/B4e7300.h"
#include "../../types/b4d09a0.h"
#include "../records/B4e7170.h"
#include "../../types/w3a4vm.h"
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
extern char g_572acc[];
#include "../records/B4e74d0.h"
#include "../records/B4ecdf0.h"
#include "../records/B4ee150.h"
extern char g_5731a8[];
int __stdcall f5221f0(int id, int idx);
#include "../records/B5003d0.h"
#include "../records/B524100.h"
extern char g_55c358[];
extern char g_574134[];
extern char g_578a80[];
#include "../records/B52cef0.h"
#include "../records/B527330.h"
#include "../records/B5228b0.h"
extern char g_572ac0[];
extern char g_572aa4[];
extern char msg_bad_arguments[];
#include "../records/B4fbc50.h"
#include "../records/B527e90.h"
#include "../records/B502eb0.h"
extern char g_55d658[];
extern char map_entity_table[];
#include "../records/B5305b0.h"
#include "../records/B5280f0.h"
#include "../records/B529a90_2.h"
#include "../records/B530ae0.h"
#include "../records/B531120.h"
extern int video_pos_y;
extern int g_5869dc;
extern int g_5869e4;
extern int g_5869f0;
extern char msg_playvideo_failed[];
extern char enum_files_list[];
#include "../../types/w3a4surf.h"
extern W3a4Surf *g_585174;
extern void *win_primary_surface;

struct W4b3_4c3b60 { int f4c3b60(int id) __asm__("__ZN4G8Pa7f4c3b60Ei"); };
struct W4b3_4c3b00 { char **ptr_array_at(int id) __asm__("__ZN4G8Pa12ptr_array_atEi"); };
struct W4b3_4c3de0 { void f4c3de0(int id, int st) __asm__("__ZN4G8Ax14quest_list_addEic"); };
struct W4b3_4c3ea0 { int quest_list_find(int id) __asm__("__ZN4G8Ar15quest_list_findEi"); };
struct W4b3_4c3ef0 { void quest_list_set_status(int idx, char st) __asm__("__ZN4G8Ar21quest_list_set_statusEic"); };
struct W4b3_4c3ed0 { char *quest_list_at(int idx) __asm__("__ZN4G8Ar13quest_list_atEi"); };
struct W4b3_4c3be0 { char quest_state_get_status() __asm__("__ZN4G8Qb22quest_state_get_statusEv"); };
struct W4b3Region;
struct W4b3_4c5ec0 { W4b3Region *region_map_get_region(int id) __asm__("__ZN4G9Tm21region_map_get_regionEi"); };
struct W4b3Region {
    void map_region_set_name(char *s) __asm__("__ZN4G9Ob19map_region_set_nameEPKc");
    int map_region_has_race(unsigned char race) __asm__("__ZN4G9Ob19map_region_has_raceEi");
    int map_region_has_faith(unsigned char faith) __asm__("__ZN4G9Ob20map_region_has_faithEi");
    void map_region_set_race(unsigned char race, int on) __asm__("__ZN4G9Ob19map_region_set_raceEii");
    void map_region_set_faith(unsigned char faith, int on) __asm__("__ZN4G9Ob20map_region_set_faithEii");
};
#define W4B3_REGIONS ((W4b3_4c5ec0 *)(g_5aa12c + 0x4dd8))
struct W4b3Region2 {
    void map_region_enum_adjacent_regions(unsigned tag, lom_svpay proc, GameScript *vm) __asm__("__ZN4G9Ob32map_region_enum_adjacent_regionsEjPiP4G9Vm");
    void f4c6fd0(int loc, unsigned tag, lom_svpay proc, GameScript *vm) __asm__("__ZN4G9Ob7f4c6fd0EijPiP4G9Vm");
};
extern char g_55da74[];
extern char g_55da94[];
extern char g_5aec60[];
extern char g_55dac4[];
struct W4b3Scen {
    int scenario_flags_get(int id, int *out) __asm__("__ZN4G9Fl18scenario_flags_getEiPj");
    int f4c9090(int id) __asm__("__ZN1S1fEi$a080fc96");
};
#define W4B3_SCEN ((W4b3Scen *)g_5aec60)
extern int current_player;
struct __attribute__((aligned(8))) W4b3Ent { char unk0[0x1c]; char lom_gap_0[28]; int f1c; char lom_gap_1[4]; char unk20[0x28 - 0x20]; char lom_gap_2[8]; int f28; char lom_gap_3[4]; char unk2c[0x48 - 0x2c]; char lom_gap_4[28]; int f48; char lom_gap_5[4]; char unk4c[0x548 - 0x4c]; char lom_gap_6[776]; int f548; };
struct W4b3_4f6000 { W4b3Ent *f4f6000(int id) __asm__("__ZN11EntityTable3getEi"); };
struct W4b3_4fbe60 { W4b3Ent *f4fbe60(W4b3Ent *prev, int z) __asm__("__ZN5G10Fl26entity_table_next_of_classEP5G10Fei"); };
extern char msg_no_sprite[];
extern char str_fopen_rb[];
extern char g_5725a4[];
struct _iobuf;
extern "C" _iobuf *__cdecl fopen(const char *, const char *) __asm__("_lom_crt_fopen");
extern "C" int __cdecl fclose(_iobuf *);
extern "C" char *__cdecl strstr(const char *, const char *);
struct __attribute__((aligned(8))) W4b3Slot {
    int unit_is_leader() __asm__("__ZN5G12Sl14unit_is_leaderEv");
    int f522350(int owner, int idx, int *out) __asm__("__lom_abi_b59eeafc86");
    char d[0x4c];
char lom_gap_0[44]; };
struct __attribute__((aligned(8))) W4b3Unit {
    char u0[0x28];
    char lom_gap_0[40]; int f28;
    char lom_gap_1[4]; char u2c[0x4c - 0x2c];
    char lom_gap_2[32]; int unit_count;
    char lom_gap_3[4]; char u50[0xc4 - 0x50];
    char lom_gap_4[108]; W4b3Slot slots[1];
    int army_is_prisoner() __asm__("__ZN5G8Ent16army_is_prisonerEv");
};
struct W4b3Imp {
    void mount_sprites_set_facing(int x) __asm__("__ZN6G7Tr3b24mount_sprites_set_facingEi");
    void mount_sprites_set_action(int x) __asm__("__ZN6G7Tr3b24mount_sprites_set_actionEj");
};
struct W4b3Face { void imp_player_set_heading(int x) __asm__("__ZN4G6Sw22imp_player_set_headingEi"); };
struct W4b3Army {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30(int x, int on);
    void f4f5b70(int x) __asm__("__ZN6Holder1fEi$147de341");
    int f47d680(lom_iptr x) __asm__("__ZN4Cls712cls7_nonnullEPv");
    void f411b50(int x) __asm__("__ZN5ArmyH14army_tu_411b50Ei");
};
#define W4B3_IMP(u) ((W4b3Imp *)((char *)(u) + 0x55c))
#define W4B3_FLD(u, o) (*(W4b3Face **)((char *)(u) + (o)))
extern char g_5726bc[];
extern char g_5726cc[];
struct W4b3Page {
    int f4a2420(char *s) __asm__("__ZN5G7Pbm12gfx_save_lbmEPc");
    int f43b500(char *s) __asm__("__ZN8E1BmpSrc9bmp_writeEPKc");
};
struct W4b3Pages {
    int graphic_load_page_lbm(char *s) __asm__("__ZN8G6ImpArr21graphic_load_page_lbmEl");
    W4b3Page *graphic_get_page(int id) __asm__("__ZN8G6ImpArr16graphic_get_pageEi");
};
#define W4B3_PAGES ((W4b3Pages *)imp_table)
static inline char *w4b3_pop_str_r(GameScript *vm)
{
    ScriptValue v = vm_pop_raise(vm);
    int e = vm->error_code;
    vm->error_code = 0;
    vm->error_aux = 0;
    if (e != 0)
        return 0;
    if ((char)v.tag != 8) {
        vm->throw_error(0xe);
        return 0;
    }
    return v.s;
}
extern char g_5726dc[];
extern char g_5726f8[];
struct __attribute__((aligned(8))) W4b3Pic { int f0; char lom_gap_0[4]; int w; char lom_gap_1[4]; int h; };
struct W4b3Pages2 { W4b3Pic **f492de0(int id) __asm__("__ZN8G6ImpArr7f492de0Ei"); };
#define W4B3_PAGES2 ((W4b3Pages2 *)imp_table)
extern char g_57276c[];
#define W4B3_PIC_NAME(p) (*(char **)((char *)(p) + 0x1c))
struct __attribute__((aligned(8))) W4b3Dood {
    char d0[0xc];
    char lom_gap_0[4]; int w;
    int h; LOM_PAD(4);
    void doodad_clamp_rect() __asm__("__ZN5G6Pl417doodad_clamp_rectEv");
};
struct W4b3Doods { W4b3Dood *graphic_get_doodad(int id) __asm__("__ZN8G6ImpArr18graphic_get_doodadEi"); };
#define W4B3_DOODS ((W4b3Doods *)imp_table)
struct W4b3Dlg {
    void *f5005f0(int id) __asm__("__ZN5G10Tb14win_get_dialogEj");
    void f500570(int id) __asm__("__ZN5G10Tc15win_free_dialogEj");
};
#define W4B3_DLG ((W4b3Dlg *)&g_dialog_reg)
struct W4b3Pages3 { void graphic_free_index(int id) __asm__("__ZN8G6ImpArr18graphic_free_indexEi"); };
#define W4B3_PAGES3 ((W4b3Pages3 *)imp_table)
extern char msg_no_page[];
extern char g_57280c[];
extern char g_5727fc[];
struct W4b3Surf;
struct W4b3Dood2 {
    W4b3Surf *s;
    int a, b, c, d;
    int doodad_is_valid() __asm__("__ZN5G6Pl415doodad_is_validEv");
};
struct W4b3Surf { void f496250(W4b3Dood2 *dst, int a, int b, int c, int d) __asm__("__ZN4D1Tr9tile_rowsEP4D1R5iiii"); };
extern char g_572874[];
extern char g_572904[];
extern char g_5728e8[];
struct W4b3Btn { int f0; void *f4; int f8; };
struct W4b3Edit { char d0[0x14]; W4b3Pic **f14; };
struct W4b3Ctls {
    W4b3Btn *graphic_get_button(int id) __asm__("__ZN8G6ImpArr18graphic_get_buttonEi");
    W4b3Edit *graphic_get_edit_box(int id) __asm__("__ZN8G6ImpArr20graphic_get_edit_boxEi");
};
#define W4B3_CTLS ((W4b3Ctls *)imp_table)
