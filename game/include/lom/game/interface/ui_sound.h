#pragma once
#include "../../types/sound_manager.h"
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

extern "C" __declspec(dllimport) int __stdcall ShowCursor(int);

extern "C" __declspec(dllimport) void *__stdcall GetCursor(void);
extern "C" __declspec(dllimport) void *__stdcall SetCursor(void *);
extern "C" __declspec(dllimport) void *__stdcall LoadCursorA(void *, const char *);
extern "C" __declspec(dllimport) int __stdcall SetCursorPos(int, int);
extern int g_5a7adc;
struct G4CImp { void imp_player_set_sequence(int) __asm__("__ZN4G6Sw23imp_player_set_sequenceEi"); };
struct G4CRes { void f503040(int) __asm__("__ZN4D1Us8ui_stateEi"); };
struct G4CRc { int l, t, r, b; };
struct G4CBox { void f471490() __asm__("__ZN11J1Obj4714907f471490Ev"); G4CRc *widget_get_rect(G4CRc *out) __asm__("__lom_abi_4151f57876"); };
struct __attribute__((aligned(8))) G4CClip {
    char p00[0x14];
    char lom_gap_0[4]; int cl; int  ct; int  cr; int  cb;
    int dirty_region_add_rect(G4CRc r);
    int f476fb0(G4CRc r);
    int dirty_region_merge_rect(G4CRc r);
    int f477010(G4CRc r) __asm__("__lom_abi_ec0c9fa94e");
};
struct __attribute__((aligned(8))) G4CSv { unsigned tag; char lom_gap_0[4]; int i; };
struct G4CVm {
    char p00[0x50];
    char lom_gap_0[80]; G4CSv *stack;
    int sp;
    char p58[0x90 - 0x58];
    char lom_gap_1[20]; int err;
    char lom_gap_2[4]; char p94[0xa4 - 0x94];
    char lom_gap_3[16]; int aux;
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void f4d05e0(unsigned, lom_svpay) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
};
extern G4CVm *game_script_vm;
extern char g_5aa08c[];
struct G4CCur { int a; void *h; unsigned f; };
struct G4CUi {
    int f0; char lom_gap_0[4]; int  f4; int  f8;
    char pc[0x30 - 0xc];
    char lom_gap_1[4]; int f30; int  f34; int  f38;
    char lom_gap_2[4]; char p3c[4];
    char lom_gap_3[4]; int f40; char lom_gap_4[4]; int  f44; char lom_gap_5[4]; int  f48; char lom_gap_6[4]; int  f4c;
    char lom_gap_7[4]; char p50[0x70 - 0x50];
    char lom_gap_8[32]; int f70;
    char lom_gap_9[4]; char p74[0x90 - 0x74];
    char lom_gap_10[28]; int f90;
    char p94[0xb0 - 0x94];
    unsigned fb0; unsigned  fb4; unsigned  fb8;
    char lom_gap_11[4]; int fbc; int  fc0; int  fc4; int  fc8;
    char pcc[0xe8 - 0xcc];
    int fe8; int  fec; int  ff0;
    char pf4[0x114 - 0xf4];
    char lom_gap_12[32]; int f114;
    char p118[0x14c - 0x118];
    char lom_gap_13[32]; int f14c;
    char p150[0x164 - 0x150];
    int f164; int  f168; int  f16c;
    G4CImp *f170;
    char p174[4];
    unsigned f178;
    char p17c[4];
    int f180; int  f184; int  f188; int  f18c; int  f190; int  f194; int  f198;
    int cursor_drag_box_active();
    void f471950() __asm__("__ZN4E1Ui8ui_frameEv");
    void cursor_overlay_erase();
    void cursor_set_position(int x, int y);
    void cursor_redraw();
    int cursor_set_type(unsigned a);
    void drag_box_start();
    void f472700(int a, int b, int c);
    void drag_box_stop();
    void f472b80(int a, int b);
    int *drag_box_rect_pointer();
    void f473870(int a);
    void tooltip_hide();
    void tooltip_reset();
    void tooltip_tick();
    void tooltip_set_borders(int *r);
    void cursor_warp(int x, int y, int c);
    G4CCur cursor_save_state();
    void cursor_restore_state(G4CCur *in);
    void cursor_show_system();
    void cursor_show_wait();
};
struct G4CBuf5 {
    int f0, f4, f8, fc;
    char *f10;
    void f4726d0();
};

extern int g_583650, surface_memory_bytes;
struct G4CV4 {
    int a, b, c, d;
    G4CV4();
    G4CV4(const G4CV4 &o);
};
struct G4CBase94 { void surface_clear_fields() __asm__("__ZN4G6Pl20surface_clear_fieldsEv"); };
struct __attribute__((aligned(8))) G4CB9 : G4CBase94 {
    char p00[0x20];
    char lom_gap_0[32]; int f20; int  f24;
    G4CB9 *f474e40();
};
struct __attribute__((aligned(8))) G4CPix {
    char p00[0x904];
    char lom_gap_0[256]; unsigned char s904;
    char p905[3];
    unsigned char s908;
    char p909[3];
    unsigned char s90c;
    char p90d[3];
    unsigned char s910;
    char p911[3];
    unsigned char s914;
    char p915[3];
    unsigned char s918;
    void pixel16_to_rgb(unsigned *r, unsigned *g, unsigned *b, unsigned px);
};
struct G4CSurf {
    virtual int __stdcall v0();
    virtual unsigned long __stdcall v1();
    virtual unsigned long __stdcall rel();
    virtual int __stdcall v3();
    virtual int __stdcall v4();
    virtual int __stdcall v5();
    virtual int __stdcall v6();
    virtual int __stdcall fast(int x, int y, G4CSurf *s, void *r, int f);
    virtual int __stdcall v8();
    virtual int __stdcall v9();
    virtual int __stdcall v10();
    virtual int __stdcall v11();
    virtual int __stdcall v12();
    virtual int __stdcall v13();
    virtual int __stdcall v14();
    virtual int __stdcall v15();
    virtual int __stdcall v16();
    virtual int __stdcall v17();
    virtual int __stdcall v18();
    virtual int __stdcall v19();
    virtual int __stdcall v20();
    virtual int __stdcall v21();
    virtual int __stdcall getdesc(void *desc);
    virtual int __stdcall v23();
    virtual int __stdcall v24();
    virtual int __stdcall lock(void *r, void *d, int f, int e);
    virtual int __stdcall v26();
    virtual int __stdcall v27();
    virtual int __stdcall v28();
    virtual int __stdcall v29();
    virtual int __stdcall v30();
    virtual int __stdcall v31();
    virtual int __stdcall unlock(void *p);
};
struct G4CDDraw {
    virtual int __stdcall v0();
    virtual int __stdcall v1();
    virtual int __stdcall v2();
    virtual int __stdcall v3();
    virtual int __stdcall v4();
    virtual int __stdcall v5();
    virtual int __stdcall create(void *desc, G4CSurf **out, void *outer);
    virtual int __stdcall v7();
    virtual int __stdcall v8();
    virtual int __stdcall v9();
    virtual int __stdcall v10();
    virtual int __stdcall v11();
    virtual int __stdcall v12();
    virtual int __stdcall v13();
    virtual int __stdcall v14();
    virtual int __stdcall v15();
    virtual int __stdcall v16();
    virtual int __stdcall v17();
    virtual int __stdcall v18();
    virtual int __stdcall v19();
    virtual int __stdcall setcoop(void *hwnd, int flags);
    virtual int __stdcall setmode(int w, int h, int bpp);
    virtual int __stdcall waitvb(int a, int b);
};
struct G4CDesc {
    int size, flags, h, w;
    char p10[0x48 - 0x10];
    int pfsize, pfflags, p50, bpp, rm, gm, bm, p64, caps;
};
struct G4CGfx {
    char p00[0x680];
    char lom_gap_0[224]; G4CDDraw *dd;
    G4CSurf *surf[1];
    int display_create_offscreen_surface(int i, int w, int h, int bpp);
    int display_init_directdraw();
    void display_restore_primary();
    void display_unlock_back_buffer(int *p);
    void display_unlock_render_buffer(int *p);
    void display_shutdown();
    struct G4CStat *display_lock_back_buffer();
    struct G4CStat *display_lock_render_buffer();
    void display_present_back_buffer();
};
extern int __cdecl g4c_4756f0(int hr, const char *what) __asm__("__Z18ddraw_check_resulti");
extern int __stdcall g4c_533840(int guid, void *out, int outer);
struct G4CPix2 {
    char p00[0x684];
    char lom_gap_0[228]; G4CSurf *surf[1];
    char pp[0x904 - 0x688];
    char lom_gap_1[24]; int s904;
    unsigned char s908;
    char p909[3];
    int s90c;
    unsigned char s910;
    char p911[3];
    int s914;
    unsigned char s918;
    char p919;
    unsigned short m91a; unsigned short  m91c; unsigned short  m91e;
    int rgb_to_pixel16(int r, int g, int b);
    void display_detect_pixel_format(int i);
};

struct G4CObj95 { void surface_free() __asm__("__ZN4G6Pl12surface_freeEv"); };
extern G4CObj95 g_5832a8, g_583288;
extern int sound_queue_memory_bytes, g_5832e8;
extern int __cdecl ddraw_check_result(int hr);
extern int __cdecl ddraw_check_result(int hr, const char *what) __asm__("__Z18ddraw_check_resulti");
extern int __cdecl f475710(int code) __asm__("__Z18ddraw_error_stringi");
extern void __cdecl f53a320(char *base, int n, int sz, int (__cdecl *cmp)(const void *, const void *));
extern int __cdecl f476f50(const void *a, const void *b) __asm__("__Z1fP1PS0_");
struct G4CQ {
    int n, a, b, c;
    char *data;
    void dirty_region_sort();
    void dirty_region_clear_fields();
};
#include "../records/G4CT3.h"
extern void __cdecl f478910();
extern void __cdecl tracked_static_surface_a_dtor();
extern void __cdecl tracked_static_surface_b_dtor();
struct G4CSndI {
    virtual int __stdcall v0();
    virtual int __stdcall v1();
    virtual int __stdcall v2();
    virtual int __stdcall v3();
    virtual int __stdcall v4();
    virtual int __stdcall v5();
    virtual int __stdcall v6(int a, int b);
};
extern int g_584d54;
extern int __stdcall f533858(int a, void *out, int b);
struct G4CSnd {
    char p00[0x13b4];
    char lom_gap_0[468]; G4CSndI *i13b4;
    int sound_manager_init_directsound();
};

struct G4CRel { virtual int __stdcall v0(); virtual int __stdcall v1(); virtual int __stdcall rel(); };
struct G4CS {
    int f0;
    char p04[0x10];
    int *slot[0x32];
    char pad[0x17c - 0x14 - 0x32 * 4];
    int ent[1];
    void sound_release_static_slots();
    void sound_subtract_buffer_bytes(int *p) __asm__("__ZN9G4CSndObj27sound_subtract_buffer_bytesEP5G4CSn");
    void sound_release_slot(int *dst, G4CRel **pp);
};
struct __attribute__((aligned(8))) G4CSf {
    char p00[0x136c];
    char lom_gap_0[448]; int f136c;
    int f1370;
    char pad[0x13b4 - 0x1374];
    char lom_gap_1[20]; void *f13b4;
    void sound_set_effects_volume(int v);
    void sound_set_speech_volume(int v);
};
extern int g_5832f0;
struct __attribute__((aligned(8))) G4CE {
    int a[0x34];
    void ambient_list_add(int v);
    G4CE *f47a730();
    void f47a770();
char lom_gap_0[16]; };

extern void __stdcall f539eb0(void *, int, int, void (__cdecl *)());
struct __attribute__((aligned(8))) G4CA {
    char p00[0x788];
    char lom_gap_0[248]; int f788;
    void sound_stop_ambient_loop() __asm__("__ZN9G4CSndObj23sound_stop_ambient_loopEv");
    void sound_play_ambient_loop(int i) __asm__("__ZN9G4CSndObj23sound_play_ambient_loopEi");
    void sound_set_terrain_ambience(int v);
};
#include "../records/G4CBq.h"
struct G4CB {
    char p00[0x255a4];
    G4CBq q;
    void f47b490(int a, int b, int c);
};
struct G4CB0 {
    int a;
    char p04[0x64];
    int f68, f6c, f70, f74, f78;
    G4CB0 *f47b500();
};
struct G4CB5 {
    int a;
    int e[6][5];
    int f7c, f80;
    void edit_input_enable();
};
#include "../../types/g4_records.h"

struct G4CCq {
    void ring_queue_init(int a, int b) __asm__("__ZN4G8Bm15ring_queue_initEii");
    int ring_queue_pop(void *p) __asm__("__ZN6G9Ring14ring_queue_popEPv");
    int ring_queue_count() __asm__("__ZN6G9Ring16ring_queue_countEv");
    int ring_queue_push(void *p) __asm__("__ZN6G9Ring15ring_queue_pushEPv");
};
struct __attribute__((aligned(8))) G4CL1 {
    int on;
    char lom_gap_0[4]; int pad;
    char lom_gap_1[4]; G4CCq q;
    int path_job_has_request();
    int path_job_pop_request(void *p);
};
struct __attribute__((aligned(8))) G4CL2 {
    int on;
    char lom_gap_0[4]; char p04[0x1c];
    char lom_gap_1[20]; G4CCq q;
    int path_job_has_result();
    int path_job_push_result(void *p);
    int path_job_pop_result(void *p);
    void path_job_queues_init(lom_iptr a, lom_iptr b);
    void path_job_queues_drain();
};
struct G4CL3 {
    char p00[0x228b4];
    char lom_gap_0[24924]; void *ev;
    void *th;
    G4CL2 sub;
    int path_job_take_result(void *p);
    void path_worker_start_thread();
};
struct G4CY { void f531bf0() __asm__("__ZN5D2Z9b7z9_initEv"); };
struct G4CEn;
struct __attribute__((aligned(8))) G4CWa {
    char p[0xc0];
    char lom_gap_0[104]; int fc0;
    char q[0x2e8 - 0xc4];
    int f4b17d0(G4CEn *e, int a, int b, int c) __asm__("__ZN5G7Map7f4b17d0EP4G7Eniii");
    int f4b13a0(int i) __asm__("__ZN4G7Zz7f4b13a0Ei");
    int army_compute_path(void *a, void *b) __asm__("__ZN4G7Zz17army_compute_pathEP5ArmyCPi");
    int map_path_make_straight_moves(G4CEn *e, int a, int b, void *c, void *d) __asm__("__ZN5G7Map28map_path_make_straight_movesEPviiPcPi");
};
struct __attribute__((aligned(8))) G4CWb : G4CWa, G4CY {};
extern G4CWb *__cdecl map_get() __asm__("__ZN4G9Ct7map_getEv");

struct G4CRl {
    int n, x, area, pad;
    int *arr;
    void dirty_region_remove_at(int i);
};
struct G4CVec {
    int cap; char lom_gap_0[4]; int  cnt;
    lom_iptr *data;
    int sound_queue_add(lom_iptr v);
};
struct G4CSn { virtual int __stdcall v0(); virtual int __stdcall v1(); virtual int __stdcall rel(); virtual int __stdcall caps(void *p); virtual int __stdcall v4(); virtual int __stdcall v5(); virtual int __stdcall v6(); virtual int __stdcall v7(); virtual int __stdcall v8(); virtual int __stdcall st(unsigned *o); virtual int __stdcall v10(); virtual int __stdcall v11(); virtual int __stdcall play(int a, int b, int c); virtual int __stdcall v13(); virtual int __stdcall v14(); virtual int __stdcall vol(int a); virtual int __stdcall v16(); virtual int __stdcall v17(); virtual int __stdcall stop(); virtual int __stdcall v19(); virtual int __stdcall restore(); };
struct G4CS2 {
    G4CSn *slot[5];
    char pad[0xf0 - 0x14];
    char lom_gap_0[220]; int ent[5][7];
    int sound_find_free_channel();
};

extern int sound_memory_bytes;
extern char snd_stream_critsec[];
struct G4CPtr { void *b; void *fp; void snd_stream_close() __asm__("__ZN4G7Sb16snd_stream_closeEv"); };
struct G4CSndObj {
    G4CSn *slotA[5];
    G4CSn *slotB[0x32];
    G4CSn *slotC[5];
    int entA[5][7];
    int entB[0x32][7];
    int entC[5][7];
    G4CSn *f780; G4CSn  *f784;
    int f788;
    G4CE blk[10];
    char pfac[0xfc0 - 0xfac];
    char lom_gap_0[12]; G4CSn *f0fc0;
    char pfc4[0x1368 - 0xfc4];
    char lom_gap_1[20]; int f1368; int  f136c; int  f1370; int  f1374; int  f1378;
    char p137c[0x1398 - 0x137c];
    char lom_gap_2[8]; int f1398;
    char lom_gap_3[4]; int f139c; int  f13a0;
    char p13a4[0x13ac - 0x13a4];
    int f13ac;
    char lom_gap_4[4]; char p13b0[0x13b4 - 0x13b0];
    char lom_gap_5[4]; void *f13b4;
    int sound_stop_owner_channels();
    void sound_stop_all_channels();
    int sound_load_static(int id);
    int sound_load_wav_buffer(int id, int *slot);
    void sound_subtract_buffer_bytes(G4CSn *p);
    void sound_release_idle_dynamic_slots();
    void music_fade_out();
    void music_set_volume(int v);
    void sound_set_ambient_volume(int v);
    void sound_stop_ambient_loop();
    void sound_play_ambient_loop(int i);
    void sound_ambient_tick(int i);
    void sound_play_ambient_effect_random_pan(int i, int x);
    void snd_play_faith_music(int i) __asm__("__ZN4G7Mu20snd_play_faith_musicEi");
    int sound_manager_shutdown();
    void sound_play_smart(int v);
    void f478c00(int v) __asm__("__ZN5E1Snd15snd_play_478c00Ei");
};
extern SoundManager g_585408;
struct G4CCs { void f47af50() __asm__("__ZN11D3Wld47af5027map_update_terrain_ambienceEv"); int f4a61e0(int a, int b) __asm__("__lom_abi_c657faba73"); int f4a6e60(int a, int b) __asm__("__ZN3Map7find_idEii"); };
extern G4CCs g_5ae958;
extern int __cdecl f53a110();
struct G4CLnk { G4CLnk *next; void dialog_close(int a) __asm__("__ZN5G5Win12dialog_closeEi"); };
struct G4CBb {
    char p00[0x25318];
    char lom_gap_0[1440]; G4CLnk *head;
    char pad[0x255a4 - 0x2531c];
    char lom_gap_1[304]; char tail[1];
    void edit_mode_set(int p);
};

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void *);
extern "C" __declspec(dllimport) void *__stdcall CreateEventA(void *, int, int, const char *);
extern void *__cdecl f53aaa0(void *fn, int a, void *arg);
extern void __stdcall path_worker_thread(void *p);
extern void __stdcall f539ff0(void *base, int sz, int n, void *ctor, void *dtor);
extern void __stdcall f47f4e0() __asm__("__ZN7G5Rec14C1Ev");
extern void __stdcall f47f510() __asm__("__Z21ui_counter_dec_47f510v");
extern int g_58341c;
struct G4CEnt { int f0; char p[0x16]; unsigned char c; char q[1]; };
struct G4CT {
    lom_iptr a; int b; int  c; int  d;
    G4CEnt ent[0x100];
    int f1c10;
    G4CT *f47eb20(lom_iptr w, int x, int y, int z);
    int font_text_width(unsigned char *s, int n);
};
extern G4CUi g_5a9e04;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void *);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
struct __attribute__((aligned(8))) G4CQq {
    char d[0x18];
    G4CQq() __asm__("__lom_thisret___ZN4G8Bm7f4c4af0Ev");
    ~G4CQq() __asm__("__lom_thisret___ZN4G8Bm7f4c4b00Ev");
    void ring_queue_free() __asm__("__ZN4G9Rb15ring_queue_freeEv");
    int ring_queue_push(void *p) __asm__("__ZN6G9Ring15ring_queue_pushEPv");
char lom_gap_0[16]; };
struct G4CLQ {
    void *ev;
    int b;
    G4CQq q1; G4CQq  q2;
    char cs1[0x18]; char  cs2[0x18];
    int f68;
    char cs3[0x18];
    int on;
    G4CLQ();
    ~G4CLQ();
    int path_job_submit_request(void *p);
    int path_job_pop_request(void *p) __asm__("__ZN5G4CL120path_job_pop_requestEPv");
    void f47c040(void *p) __asm__("__ZN10D3Pn47c04024path_worker_compute_moveEPi");
    void f47c280(void *p);
    void f47c370(void *p);
    void f47c350() __asm__("__Z11tail_47c350v");
    int path_job_push_result(void *p) __asm__("__ZN5G4CL220path_job_push_resultEPv");
    struct G4CWb *map_get() __asm__("__ZN4G9Ct7map_getEv");
};
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned long);
#include "../records/G4CPl.h"
struct __attribute__((aligned(8))) G4CEn {
    char p00[0x1c];
    char lom_gap_0[28]; int f1c;
    char lom_gap_1[4]; char p20[0x10];
    char lom_gap_2[16]; unsigned f30;
    char lom_gap_3[4]; char p34[0x14];
    char lom_gap_4[20]; int f48;
    int f420890(int a) __asm__("__ZN4Self14army_tu_420890Ei");
    void f4176d0(int a) __asm__("__ZN7A4176d014army_tu_4176d0Ei");
};
struct G4CPk { int d[59]; };

extern G4CBufL g_583308;
struct G4CCom {
    char p00[0x228b4];
    char lom_gap_0[24924]; void *ev;
    char p228b8[4];
    G4CLQ lq;
    G4CEn *f485080(int id, int k) __asm__("__ZN9GameState11lookup_armyEii");
    int f47c610(int *p);
    int path_request_submit(int *p, unsigned fl);
    int path_job_take_result(void *p) __asm__("__ZN5G4CL320path_job_take_resultEPv");
    int f480850(void *p) __asm__("__lom_abi_513bd4c8f5");
    void f47c8b0();
};
struct G4CCmbG { G4CEn *f485080(int id, int k) __asm__("__ZN9GameState11lookup_armyEii"); int *f482ac0(int id, int k) __asm__("__ZN9GameState4findEii"); };
extern G4CCmbG g_5aa12c;
#pragma pack(push, 1)
struct G4CPkS {
    char h0[4];
    char kind;
    char h5[0x15 - 5];
    int w15, w19, w1d, w21, w25, w29, w2d, w31, w35, w39;
    char tail[0x108 - 0x3d];
};
#pragma pack(pop)
extern "C" __declspec(dllimport) unsigned __stdcall timeKillEvent(unsigned);

struct __attribute__((aligned(8))) G4CEd { char d[0xd0]; ~G4CEd() __asm__("__lom_thisret___ZN4G4CE7f47a770Ev"); char lom_gap_0[16]; };
struct __attribute__((aligned(8))) G4CT3d { char d[0xc]; ~G4CT3d() __asm__("__lom_thisret___ZN5G4CT37f477f40Ev"); char lom_gap_0[12]; };
struct __attribute__((aligned(8))) G4CPc { char d[0x12c]; ~G4CPc() __asm__("__lom_thisret___Z7op_noopP10GameScript"); char lom_gap_0[12]; };
struct __attribute__((aligned(8))) G4CSndD {
    char p00[0x78c];
    char lom_gap_0[252]; G4CEd blk[10];
    char pad[0xfb4 - 0xfac];
    G4CT3d t3;
    G4CPc pcs[2];
    char p1218[0x1224 - 0x1218];
    char cs[0x18];
    char tail[0x13b8 - 0x123c];
    ~G4CSndD();
char lom_gap_1[24]; };
extern int __cdecl f53a090(char *buf, const char *fmt, ...);
struct G4CStat {
    lom_iptr a; int b; char lom_gap_0[4]; int  c; char lom_gap_1[4]; int  d; char lom_gap_2[4]; int  e; char lom_gap_3[4]; int  f; LOM_PAD(4); lom_iptr g; lom_iptr h;
    void surface_clear_fields() __asm__("__ZN4G6Pl20surface_clear_fieldsEv");
    void surface_free() __asm__("__ZN4G6Pl12surface_freeEv");
    G4CStat()
    {
        surface_memory_bytes += 0x20;
        surface_clear_fields();
    }
    ~G4CStat()
    {
        surface_memory_bytes -= 0x20;
        surface_free();
    }
};
struct G4CFS { char *p; int w; char lom_gap_0[4]; int h; char lom_gap_1[4]; int pitch; };
struct G4CGl { int a0, a1, a2, a3, a4, a5; unsigned char b0, b1, b2, b3; };
struct G4CFnt {
    G4CFS *s; int adv; int h; int sp; G4CGl g[256];
    int font_line_break_length(char *str, int lim);
    int font_collect_letters(int x, int y, char *str);
    void f47eb90(unsigned c, int x, int y) __asm__("__ZN10D3Bb47eb9018font_measure_glyphEjii");
};
struct G4CR { int l, t, r, b; };
struct G4CDr { void f494e60(G4CR r, unsigned a) __asm__("__lom_abi_874d79de90"); void f494a50(int a, int b, int c, int d, unsigned e) __asm__("__ZN4E2Ln8line_xorEiiiij"); };
struct G4CRL {
    int n; int p4, p8, pc; G4CR *r;
    void dirty_region_draw_outlines(G4CDr *d, unsigned a);
};
struct G4CS5 { int v[5]; };
struct G4CRs { int f47b920(unsigned m, int x, int y) __asm__("__ZN10D3Ui47b92020mouse_capture_47b920Eiii"); };
struct G4CRn { int edit_input_gesture_code(); int edit_input_get_data(int k); int edit_input_handle_mouse(unsigned m, int x, int y); };
struct G4CWh { void *h; int f4c9810() __asm__("__ZN5G9Dlg7f4c9810Ev"); };
extern int app_quit_flag;

extern unsigned g_5a7c74, g_5a7c78;
struct G4CRcv { int id, a, b, n, e, f, g, h, i; char data[0xc8]; unsigned char fl; char pad[0xf8 - 0xed]; };
