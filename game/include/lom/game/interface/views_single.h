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

extern "C" void *memset(void *, int, unsigned) __asm__("_lom_crt_memset");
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

#include "../../types/e4_records.h"
extern "C" E4File *f539610(const char *path, const char *mode);
extern "C" int f539580(E4File *fp, const char *fmt, ...);
extern "C" int f5394d0(E4File *fp);
extern "C" char *f53b350(char *buf, int n, E4File *fp);
extern "C" E4File *f53bad0(void);
extern "C" void f53a790(const char *path);
extern "C" int f53a140(E4File *fp, int off, int whence);
extern char str_mode_wb[];
extern char str_fopen_rb[];
extern char str_format_s[];
#include "../records/E4Rs.h"

extern int __cdecl f4a2380(const char *name, unsigned char *out);
extern char g_5aea70[];
extern int pixel_red_shift;
extern unsigned char g_5853f0;
extern int pixel_green_shift;
extern unsigned char g_5853f8;
extern int pixel_blue_shift;
extern unsigned char g_585400;

extern unsigned char ui_edge_scroll_dir;
#include "../records/E4Im.h"
extern E4Im g_5a9e04;
#include "../records/E4Rl.h"
#include "../records/E4Vw.h"
extern int surface_memory_bytes;
#include "../records/E4Pl.h"
struct E4GBase {
    virtual void v0() __asm__("__ZN5G11Lg31pal_change_texture_light_tablesEli");
    virtual void v1() __asm__("__ZN4E4Vw7f519480Ei");
    virtual void v2() __asm__("__ZN4E4Vw21view_blit_dirty_rectsEP4E4Rl");
    virtual void v3(int) __asm__("__ZN7E4GBase2v3El");
    virtual int v4(int, int);
    virtual void v5() __asm__("__ZN4S51722map_view_update_vertexEii");
    virtual void v6() __asm__("__ZN4D2Gr26map_view_alloc_vertex_gridEv");
    virtual void v7() __asm__("__ZN4E4Lt35map_view_project_and_light_verticesEi");
    virtual void v8() __asm__("__ZN4N5Vw27map_view_pick_tile_at_pointEiiPi");
    virtual void v9();
    virtual void v10(int, int, int, int);
    virtual void v11() __asm__("__ZN8G3GLight3updEv");
    char p004[0x164 - 4];
    E4GBase() __asm__("__ZN8G3GLightC2Ev");
};
struct E4Ts : E4GBase {
    char p164[0x1a4 - 0x164];
    int f1a4; int  f1a8; int  f1ac; int  f1b0; int  f1b4;
    char p1b8[0x1dc - 0x1b8];
    int f1dc; int  f1e0; int  f1e4; int  f1e8; int  f1ec; int  f1f0; int  f1f4; int  f1f8; int  f1fc; int  f200;
    char p204[0x214 - 0x204];
    int f214; int  f218; int  f21c;
    char lom_gap_0[4]; char p220[0x22c - 0x220];
    char lom_gap_1[4]; int f22c[9];
    int f250[9];
    int f274; int  f278; int  f27c; int  f280;
    E4Pl pl;
    char p2a4[0x202a4 - 0x2a4];
    int f202a4; int  f202a8; int  f202ac;
    char lom_gap_2[4]; char p202b0[0x202c8 - 0x202b0];
    int f202c8;
    E4Ts();
    void f5185a0() __asm__("__ZN5G11Gr31map_view_select_visibility_testEv");
};

extern "C" int __cdecl f53a090(char *buf, const char *fmt, ...);
extern "C" void *__cdecl memset(void *, int, unsigned);
extern char g_573820[];
#include "../records/E4Ts2.h"
#include "../records/E4Ent.h"
#include "../records/E4Mp.h"
#include "../records/E4Tb.h"
#include "../records/E4Gs.h"
#include "../records/E4Ui.h"
#include "../records/E4Ck.h"
#include "../records/E4Lm.h"
#include "../records/E4Rz.h"
extern E4Lm map_entity_table;
#include "../records/E4Cu.h"
extern int g_5a8078[];
extern int ui_sort_dirty_rects;
extern unsigned char debug_step_blit_flags;
#ifdef __LP64__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
static_assert(__builtin_offsetof(E4Vw, f202ac) == 131800, "");
static_assert(__builtin_offsetof(E4Vw, f202c8) == 131832, "");
#pragma clang diagnostic pop
#endif
