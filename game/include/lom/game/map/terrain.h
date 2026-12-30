#pragma once
#include "../../types/sound_manager.h"
#include "../core/engine_protos.h"
 
#pragma once
 
#pragma once
 
#pragma once
 
#pragma once

#include "../records/TileDefs.h"

#include "../../types/map.h"

#include "../../types/game_state.h"

extern GameState g_state;                        

void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");     
void *__stdcall eng_dbg_alloc(int, const char *, int, int) __asm__("_lom_storm_SMemAlloc");
int __cdecl eng_fwrite(const void *p, int size, int n, void *fp) __asm__("_lom_crt_fwrite");    
int __cdecl eng_fread(void *p, int size, int n, void *fp) __asm__("_lom_crt_fread");           
void __cdecl eng_free(void *p) __asm__("_fclose");                  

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
        *oi =  LOM_VIEW_map_terrain_784 ;
        *of = *oi << 8;
        *ff = (float)*oi;
        return 1;
    case 2:
        *of =  LOM_VIEW_map_terrain_789 ;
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
        *oi =  LOM_VIEW_map_terrain_826 ;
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
    case 1: *o =  LOM_VIEW_map_terrain_876 ; return 1;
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
        LOM_VIEW_map_terrain_911 ;
        LOM_VIEW_map_terrain_912 ;
        return;
    }
    vm->throw_error(3);
}

void *__stdcall script_dbg_alloc(int size, const char *file, int line, int z);   
void __stdcall script_dbg_free(void *p, const char *file, int line, int z);      

static inline int vmc_dec_int(const ScriptValue *p, int *oi)
{
    switch (p->tag & 0xff) {
    case 1: *oi =  LOM_VIEW_map_terrain_947 ; return 1;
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

extern "C" char *strncpy(char *, const char *, unsigned) __asm__("_lom_crt_strncpy");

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

#include "../records/G5E12.h"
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
    void f496340(void *q, int a, int b, int c) __asm__("__ZN5D4Pl218surface_blit_keyedEP4D4Spiih");
    void f495640(void *q, int a, int b, int c, int d, int e, int f);
    int surface_allocate(int a, int b, int c);
    void surface_free();
    void surface_unlock();
    int surface_lock(G6Dds *s, lom_iptr tag);
    void f495370(lom_iptr a);
    G6Pl(G6Dds *s);
    G6Pl(int w, int h);
    G6Pl(G6Dds *s, G6O2 *o, G6O3 *c);
    G6Pl() { surface_memory_bytes += 0x20; surface_clear_fields(); }
    ~G6Pl() { surface_memory_bytes -= 0x20; surface_free(); }
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *q) { eng_dbg_free(q, eng_dbg_file, 0x3eb, 0); }
};
#include "../records/G6Pl2.h"
#include "../records/G6Pl9.h"
#include "../records/G6El.h"
#include "../records/G6Q.h"
extern int g_58341c, g_584728;
#include "../records/G6Pl4.h"
#include "../records/G6PlB.h"
#include "../records/G6Pl10.h"
#include "../records/G6Pq.h"
#include "../records/G6R.h"
#include "../records/G6Pr.h"
#include "../records/G6Pl16.h"
#include "../records/G6Rc.h"
#include "../records/G6Pl2k.h"
#include "../records/G6Mv.h"
extern int g_58676c, g_586774, g_5867b0, g_5867a8, g_5867a4, g_5867a0, g_5867b4;
#include "../records/G6Pl3.h"
#include "../records/G6Pl5.h"
#include "../records/G6Pl5b.h"
#include "../records/G6Pl6.h"
#include "../records/G6Imp.h"
#include "../records/G6Pay2.h"
#include "../records/G6Sc.h"
#include "../records/G6Res.h"
extern G6Res g_5cd34c;

#include "../records/G6ImpArr.h"
extern G6ImpArr imp_table;
#include "../records/G6C3.h"
#include "../records/G6Adv_2.h"
extern "C" void *__cdecl memmove(void *, const void *, unsigned);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned) __asm__("_lom_crt_memcpy");
#include "../records/G6Buf.h"
extern G6Buf g_583640;
extern unsigned char g_583630;
#include "../records/G6Font.h"
#include "../records/G6Tx.h"
int __stdcall f47f420(char *, int, int, int);
#include "../records/G6Ui.h"
extern G6Ui *game_script_vm;

#include "../records/G6Nd.h"
#include "../records/G6Cr.h"
#include "../../types/g6iq.h"
#include "../records/G6Pm.h"
extern G6Pm g_5ae958;

#include "../records/G6Mq.h"
#include "../records/G6Lst.h"
#include "../records/G6Sl.h"
#include "../records/G6Sa.h"
extern G6Sa g_5aebd0;
extern int g_5ae9c4, map_height;
#include "../records/G6Gx.h"
extern G6Gx g_5aa12c;
void __cdecl f45a360(int *, int *, char);
#include "../records/G6Sh.h"

extern G6Pe player_table[16];
#include "../records/G6Xx.h"
#include "../records/G6Hk.h"
extern "C" __declspec(dllimport) int __stdcall g_54d284(void *, int, int, int, int);
#include "../records/G6Tab.h"

#include "../records/G6Rs.h"
extern int g_583718;
extern int g_583730; extern lom_iptr g_583734;
#include "../records/G6Rt.h"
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

#define G2C(T, o) (*(T *)((char *)this + (o)))
#include "../../types/g8_records.h"
#include "../records/G8Gs.h"
#include "../records/G8N.h"
#include "../records/G8Pool.h"
int __stdcall f53385e(void *p, const char *file, int line, int z);

#include "../records/G8Qa.h"
#include "../records/G8Cn.h"

int __cdecl f4a2380(const char *name, char *buf);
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
#include "../records/G8Ar_3.h"
#include "../records/G8Bm.h"
#include "../records/G8Th.h"

#include "../records/G9Ring.h"
#include "../../types/g9_records.h"
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void *);

#include "../records/G9Cs.h"
struct G9Sc;
#include "../records/G9Vm.h"
struct G9Tm;
#include "../records/G9Ob.h"
extern char g_579274[];
#include "../records/G9En.h"
extern int g_584610[], g_584690[];
#include "../records/G9Pg.h"
#include "../records/G9Cb.h"
extern G9Cb map_entity_table;
extern int map_entity_high_index, g_5ae998;
int __stdcall f4e7250(int key);
int __stdcall f4e72b0(int key);

#include "../records/G9Sc.h"

#include "../records/G9Ey.h"
#include "../records/G9Cc.h"

#include "../records/G9Ez.h"
#include "../records/G9Ct.h"
extern int g_5af0d8;
extern G9Ce *map_cells;

extern int g_55d978[], g_55d998[], g_55d9b8[], g_55d9d8[];
int __stdcall f4c6160(int a, int b);
int __stdcall f4c6190(int a, int b);
extern char g_55da0c[];
extern char g_55d9f8[];

#include "../records/G9St.h"
void __stdcall scenario_send_select(int v);
extern "C" __declspec(dllimport) int __stdcall SendDlgItemMessageA(void *h, int id, unsigned msg, unsigned w, int l);
extern "C" __declspec(dllimport) int __stdcall SendMessageA(void *h, unsigned msg, unsigned w, int l);
extern "C" __declspec(dllimport) int __stdcall PostMessageA(void *h, unsigned msg, unsigned w, int l);
extern "C" __declspec(dllimport) int __stdcall IsWindow(void *h);
extern "C" __declspec(dllimport) int __stdcall IsWindowVisible(void *h);
extern "C" __declspec(dllimport) int __stdcall ShowWindow(void *h, int cmd);
extern "C" __declspec(dllimport) int __stdcall DestroyWindow(void *h);
extern "C" __declspec(dllimport) void *__stdcall CreateDialogParamA(void *inst, const char *name, void *parent, void *proc, int init);
extern char g_55dae0[];
extern int g_584d58;
int __stdcall script_console_dlg_proc(void *h, unsigned msg, unsigned w, int l);
char *f4c9920(void);
#include "../records/G9Rs.h"
#include "../records/G9Ui.h"

int f4c98c0(void);
extern char str_fopen_rb[], str_mode_wb[], script_window_overwrite_prompt[], script_window_save_title[], g_55d4bc[];
extern "C" void *f539610(const char *path, const char *mode);
extern "C" int f53b3e0(const char *s, void *fp);

struct G9Sx {
    char p0[0x5c];
    char lom_gap_0[84]; G9Lv **stk;
    int p60;
    int depth;
    char p68[0x80 - 0x68];
    char lom_gap_1[8]; int **tbl;
    char p84[0xa7c - 0x84];
    char lom_gap_2[868]; int m7c;
    char pa80[0xa90 - 0xa80];
    int mem;
    G9Sx *f4d2160(lom_iptr a, lom_iptr b);
    void f4d2180(lom_iptr a, lom_iptr b) __asm__("__ZN4E3Sx14script_vm_initEP5E3EntS1_");
    void script_vm_free_name_tree(G9Nm *n);
    void script_vm_make_string_literal(G9Val *out, char *s);
    char *f4d3110(int len) __asm__("__ZN10GameScript5allocEi");
    int f4d4310(int c, int v);
    char *f4d5ca0(lom_iptr a, int b, int *line, int *col) __asm__("__ZN4D4Sd22script_dbg_find_4d5ca0EPiiS0_S0_");
    void script_dump_error_call_stack(const char *path);
    char *f4d1a80(unsigned a, int b, int c);
    void script_show_error();
    void script_vm_new_array(G9Val *out, int n);
    void script_raise_error_message(char *msg);
    void f4d05e0(G9V2 v) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
};
extern "C" int f539580(void *fp, const char *fmt, ...);
extern int g_5d1f74;
extern "C" __declspec(dllimport) void __stdcall PostQuitMessage(int);
extern "C" int f5394d0(void *fp);

extern "C" __declspec(dllimport) int __stdcall PeekMessageA(void *msg, void *hwnd, unsigned lo, unsigned hi, unsigned remove);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

#include "../records/G9Lt.h"

extern "C" __declspec(dllimport) void *__stdcall LoadLibraryA(const char *);
extern "C" __declspec(dllimport) void *__stdcall GetProcAddress(void *, const char *);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(void *);
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(void *, const char *, const char *, unsigned);
extern "C" __declspec(dllimport) void *__stdcall CreateThread(void *, unsigned, void *, void *, unsigned, unsigned *);
extern "C" __declspec(dllimport) int __stdcall SetForegroundWindow(void *);
extern "C" __declspec(dllimport) void *__stdcall SetFocus(void *);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void *);
extern "C" __declspec(dllimport) int __stdcall GetMessageA(void *, void *, unsigned, unsigned);
extern "C" __declspec(dllimport) int __stdcall TranslateMessage(void *);
extern "C" __declspec(dllimport) int __stdcall DispatchMessageA(void *);
extern "C" __declspec(dllimport) void __stdcall DebugBreak(void);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);
extern "C" __declspec(dllimport) unsigned long __stdcall FormatMessageA(unsigned long, const void *, unsigned long, unsigned long, char *, unsigned long, void *);
extern "C" __declspec(dllimport) void *__stdcall LocalFree(void *);
extern "C" __declspec(dllimport) int __stdcall GetExitCodeThread(void *, unsigned long *);
extern "C" __declspec(dllimport) int __stdcall TerminateThread(void *, unsigned long);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);
extern "C" __declspec(dllimport) void *__stdcall CreateEventA(void *, int, int, const char *);
typedef int (__cdecl *G9F0)();
typedef int (__cdecl *G9FII)(int, int);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern "C" __declspec(dllimport) int __stdcall IsIconic(void *);
typedef int (__cdecl *G9F7)(int, void *, void *, void *, int, int, void *);
extern int ni_ip_template[4];
int f4eb3e0();
typedef int (__cdecl *G9F1)(int);
typedef int (__cdecl *G9F2)(char *, int);
typedef int (__cdecl *G9F3)(void *, int, int);
struct G9Ni;
extern G9Ni *g_58471c;
extern void *ni_ack_event;
#include "../../types/g9ni.h"

#include "../records/G9Lo.h"

#include "../records/G9Cx.h"
#include "../records/G9Cy.h"
void __stdcall net_send_add_sprite_unit(int a, int idx, int c, int d);
void __stdcall f4ecdd0(int *p);
void __stdcall f4ecdf0(int a, int b, int c, int d, int *e) __asm__("__Z27map_sprite_add_unit_to_armyiiiiPi");

#include "../records/G9Sp.h"
#include "../records/G9Sr.h"
#include "../records/G9Sq.h"

struct G9Sb {
    G9Sb() __asm__("__ZN7Holder6C2Ev");
    ~G9Sb() __asm__("__ZN7Holder6D2Ev"); virtual void scalar_dtor_slot(unsigned) __asm__("__ZN7T4ef6c016cls4_dtor_4ef6c0Ej");
};
struct G9Sd : public G9Sb {
    int p4[6];
    char lom_gap_0[24]; int f1c;
    char lom_gap_1[4]; int p20[9];
    char lom_gap_2[36]; int f44; int  f48; int  f4c; int  f50; int  f54; int  f58; int  f5c; int  f60; int  f64; int  f68; int  f6c; int  f70; int  f74;
    G9Sd(int *src);
    void f4ef600() __asm__("__ZN4G9Sz7f4ef600Ev");
};
#include "../records/G9Tk.h"

#include "../records/G9Jc.h"
#include "../records/G9Jo.h"
extern int __cdecl f53a090(char *buf, const char *fmt, ...);

#include "../records/G9Lx.h"
struct G9Fr {
    char *data;
    int state;
    char lom_gap_0[4]; int size;
    char lom_gap_1[4]; unsigned fl;
    int pad;
    G9Fr(const char *name, int a, char *buf, int n, int b) __asm__("__lom_thisret___ZN4E3Rd16file_read_4fe720EPKcjPcii");
    ~G9Fr() __asm__("__lom_thisret___ZN5G10Fi14free_if_4fe9c0Ev");
};
#include "../records/G9Cr.h"
extern G9Cr g_5d3818;
extern int gs_checksum_enabled, script_checksum;
extern "C" int f5394d0(void *fp);
extern int g_583650, g_584728;

#include "../records/G9Ir.h"

#include "../records/G9Ib.h"
struct __attribute__((aligned(8))) G9Ev {
    int type; int  v; int  idx; int  x; int  y; int  p; int  q; int  z; int  w;
    G9Ev() __asm__("__lom_thisret___ZN4G11Z14clear20_50b770Ev");
    ~G9Ev() __asm__("__lom_thisret___Z7op_noopP10GameScript");
};
#include "../records/G9Pl.h"

struct G9Cv {
    char p0[0x4848];
    char lom_gap_0[11152]; G9Lst lst;
    char p4870[0x4f88 - 0x4848 -  LOM_VIEW_map_terrain_3605 ];
    char lom_gap_1[440]; int cnt;
    char lom_gap_2[4]; char p4f8c[0x5068 - 0x4f8c];
    char lom_gap_3[36]; G9Pl pl[16];
    G9Tm *tm() { return (G9Tm *)(( LOM_VIEW_map_terrain_3609 )); }
    void map_region_update_ownership();
};
