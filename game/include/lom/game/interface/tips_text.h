#pragma once
#include "../core/engine_protos.h"
 
#pragma once

#include "../records/TileDefs.h"

#include "../../types/map.h"

#include "../../types/game_state.h"

extern GameState g_state;                        

void __stdcall eng_dbg_free(void *p, const char *file, int line, int z);     
void *__stdcall eng_dbg_alloc(int, const char *, int, int);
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

#include "../records/E1Font.h"
#include "../../types/e1_records.h"
extern "C" __declspec(dllimport) int __stdcall PeekMessageA(void *msg, void *hwnd, unsigned lo, unsigned hi, unsigned remove);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

#include "../records/E1Dr.h"
struct __attribute__((aligned(8))) E1RlM {
    char p[0x24];
    void dirty_region_draw_outlines(void *dr, int a);
};

extern int g_583650;
struct E1Rc {
    int x, y, w, h;
    E1Rc() { g_583650 += 0x10; x = 0; y = 0; w = 0; h = 0; }
    E1Rc(int x_, int y_, int w_, int h_) { g_583650 += 0x10; x = x_; y = y_; w = w_; h = h_; }
    E1Rc(const E1Rc &o) __asm__("__ZN5G4CV4C1ERKS_");
    ~E1Rc() { g_583650 -= 0x10; }
};

#include "../records/E1Cv.h"
#include "../../types/e1dd.h"
struct E1RL {
    int n, p4, p8, pc;
    E1Rect *r;
    void dirty_region_sort();
};
struct E1Ui {
    char p0[0x3c];
    char lom_gap_0[12]; E1Font *font;
    char p40[0x50 - 0x40];
    char lom_gap_1[16]; E1Cv pl;
    char p70[0xa8 - 0x70];
    char lom_gap_2[32]; E1P2 pt;
    char pb0[0xcc - 0xb0];
    char lom_gap_3[4]; int fcc; int  fd0; int  fd4; int  fd8; int  fdc; int  fe0; int  fe4;
    char pe8[0x680 - 0xe8];
    E1Dd *p680;
    E1Dd *p684;
    E1Dd *p688;
    char p68c[0x22ff4 - 0x68c];
    int f22ff4;
    char p22ff8[0x4d5ac - 0x22ff8];
    unsigned char f4d5ac;
    char p4d5ad[0x4d5cc - 0x4d5ad];
    int f4d5cc; int  f4d5d0;
    E1P2 *tooltip_compute_position(int *cnt, unsigned a, unsigned b, E1Rc r, int c);
    E1Rc tooltip_build_surface(unsigned a, unsigned b, char *s, int flag);
    void display_restore_primary();
    void f4779b0(E1Rect r, unsigned e);
    void display_blit_dirty_rects(E1RL *l);
};
