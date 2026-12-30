#pragma once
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

struct D2Cam {
    int f51a850() __asm__("__ZN4G11A16get_22ef0_51a850Ev");
    int f51b9b0() __asm__("__ZN6G11Any10any_51b9b0Ev");
    void f504ce0(int a, int b) __asm__("__ZN4E4Sc12view_refreshEii");
};
extern signed char ui_edge_scroll_dir;
extern int g_5a79c8;
extern int g_5a79cc;
extern int g_5a79d0;
extern int g_5a79d4;
extern int g_573b10[];
extern int g_573b30[];
#define D2CAM ((D2Cam *)&g_584ae8)
struct D2Vtx {
    int x, y, f2, f3, f4;
};
struct __attribute__((aligned(8))) D2Sv {
    unsigned tag;
    char lom_gap_0[4]; int i;
};
struct D2Vm {
    char p00[0x50];
    char lom_gap_0[80]; D2Sv *stack;
    int sp;
    int lim;
    char p5c[0x6c - 0x5c];
    char lom_gap_1[4]; int exit_flag;
    int quit_flag;
    char lom_gap_2[4]; char p74[0x90 - 0x74];
    char lom_gap_3[12]; int err;
    char lom_gap_4[4]; char p94[0xa4 - 0x94];
    char lom_gap_5[16]; int aux;
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void f4d05e0(unsigned tag, int *p) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
    void f4d09a0(unsigned a, lom_svpay b, int c) __asm__("__ZN10GameScript12exec_checkedEj9lom_svpayi");
};
extern D2Vm *game_script_vm;
int __cdecl f5394a0(float);
struct D2Gr {
    char pad[0x1ac - 4];
    int bytes;
    char pad2[0x202ac - 0x1b0];
    char lom_gap_0[40]; int **rows;
    int h;
    int w;
    char pad3[0x202c0 - 0x202b8];
    int gw;
    int gh;
    void f519980() __asm__("__ZN5G11Fg25map_view_free_vertex_gridEv");
    int map_view_alloc_vertex_grid();
    void map_view_get_light_level_range(int *mn, int *mx);
    int f51b2d0(D2Vtx *a, D2Vtx *b, D2Vtx *c) __asm__("__lom_abi_5caeae35dc");
    char f51b4e0(int x, int z);
    void map_view_enum_bad_faces(struct D2Vm *vm, unsigned tag, int *p);
    virtual int vs0();
    virtual int vs1();
    virtual int vs2();
    virtual int vs3();
    virtual int vs4();
    virtual int vs5();
    virtual int vs6();
    virtual int vs7(int);
};
struct __attribute__((aligned(8))) D2Tm {
    char p00[0x1b0];
    char lom_gap_0[24]; int f1b0;
};
struct D2El14 {
    int a, b, c, d, e;
    D2El14() __asm__("__lom_thisret___ZN4G11B11self_51bc20Ev");
    ~D2El14() __asm__("__lom_thisret___Z7op_noopP10GameScript");
    static void *operator new[](__SIZE_TYPE__ n) { return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
};
struct D2Rg {
    char p00[0x70];
    char lom_gap_0[64]; D2El14 *arr;
    int cnt;
    char p78[0xb8 - 0x78];
    int fb8;
    int fbc;
    D2Tm *region_map_get() __asm__("__ZN4G9Ob14region_map_getEv");
    void ai_resize_region_data();
};
struct __attribute__((aligned(8))) D2Pump {
    char p00[0x6c];
    char lom_gap_0[60]; int mode;
    void f51c540() __asm__("__ZN4G11N10sel_51c540Ev"); void f51bc40() __asm__("__ZN4G11N11post_51bc40Ev"); void f51bcc0() __asm__("__ZN4G11N11post_51bcc0Ev"); void f51bc80() __asm__("__ZN4G11N11post_51bc80Ev"); void f51c0e0() __asm__("__Z22ai_advance_phase_thunkPv"); void f51c0f0() __asm__("__ZN4G11J19add_e0_thunk_51c0f0Ev"); void f51c5d0() __asm__("__ZN4G11N11post_51c5d0Ev");
    void f51c480() __asm__("__ZN4G11N11post_51c480Ev"); void f51c1e0() __asm__("__ZN5G11N211post_51c1e0Ev"); void f51c220() __asm__("__ZN4G11N11post_51c220Ev"); void f51c260() __asm__("__ZN4G11N11post_51c260Ev"); void f51c2a0() __asm__("__ZN4G11N11post_51c2a0Ev"); void f51c2e0() __asm__("__ZN4G11N11post_51c2e0Ev"); void f51c320() __asm__("__ZN4D2Ev7f51c320Ev");
    void f51c440() __asm__("__ZN4G11N11post_51c440Ev"); void f51c610() __asm__("__ZN4G11N11post_51c610Ev"); void f51c650() __asm__("__ZN4G11N11post_51c650Ev");
    void f51bab0(int a);
};

struct __attribute__((aligned(8))) D2Ev {
    char p00[0xb8];
    char lom_gap_0[68]; int fb8;
    int fbc;
    void f51d200(D2Sv *out, int k) __asm__("__ZN4D2Ec14ev_call_51d200EP4D2Svi");
    void f51c6b0() __asm__("__ZN4G11C16ai_advance_phaseEv");
    void f51c320();
};
