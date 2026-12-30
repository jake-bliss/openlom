#pragma once
#include "script_values.h"

struct City;
struct Elem10;
enum EntityClass {
    CLS_ARMY = 0, CLS_TSPRITE = 1, CLS_BUILDING = 2, CLS_CITY = 3, CLS_SPELL = 4,
    CLS_TRANSIENT = 7, CLS_PATHMARK = 8, CLS_MISSILE = 9
};
struct Entity;
struct Map;
struct GameState;
#include "../../types/entity.h"
struct PathMark : EntityBase {                       
    int write(void *fp);                         
    int read(void *fp);                          
};
#include "../../types/aux_base.h"
struct ArmyUnit;
struct BldgUnit;
#include "../../types/entity_table.h"
#include "../../types/cell.h"
#include "../../types/loc.h"
#include "../../types/res_mgr.h"
struct LocObs {
    void fn_4c5ef0(int w, int h);                
};
struct MapGuard {
    void fn_47c4b0();                            
};
struct Rec1k {
    int state;
    char pad[0x3fc];
};
#include "../../types/player.h"
#include "../../types/unit_slot.h"
#define EF(T, o) (*(T *)((char *)this + (o)))
#define PF(p, T, o) (*(T *)((char *)(p) + LOM_PFOFF(p, T, o)))
#include "../../types/spr_obj.h"
struct __attribute__((aligned(8))) SlotM6 {
    SlotM6();
    ~SlotM6();
    char b[0x4c];
char lom_gap_0[44]; };
struct __attribute__((aligned(8))) MemA {
    MemA();
    ~MemA();
    char b[0xc];
char lom_gap_0[12]; };
struct __attribute__((aligned(8))) MemB {
    MemB();
    ~MemB();
    char b[0x24];
char lom_gap_0[36]; };
#include "../../types/rec5c.h"
#include "../../types/script_arg.h"
#include "../../types/city_slot.h"
struct Map6 {
    int loc_index(int x, int y);
    int loc_find_id_of_class(int loc, int cls);
    int insert_entity(void *e, int loc);
};
struct __attribute__((aligned(8))) GS6 {
    char p[0x482c];
    char lom_gap_0[11140]; Map6 map;
    City *make_city(int x, int y, int a, int b);
    int make_bldg(int x, int y, int *p);
};
#include "../../types/script.h"
typedef void (__cdecl *ScriptOp)(GameScript *vm);
typedef void (__cdecl *ScriptNativeFn)(GameScript *vm);
struct FieldTable {
    const PairEntry *entries;
    int count;
    int push_idx(GameScript *vm, int idx, void *base);    
    int pop_idx(GameScript *vm, int idx, void *base);     
};
struct EngRegistry {
    void *lookup_unit(int id, int kind);                  
    struct EngKind7 *lookup_kind7(int id, int kind);      
    struct EngKind3 *lookup_kind3(int id, int kind);      
    void *find(int id, int kind);                         
};
struct DialogReg { struct EngDialog *lookup(int id); };
struct Reg5a7b50 { struct EngObj498040 *lookup(int id); };
struct HelpPanels { void uncheck_all(); };
struct QuestLog { void clear(); };
struct S12Script : GameScript {
    int pop_short(short *out);
};
#include "../../types/pal_ent.h"
struct S12Core {
    char p[0x700];
    int go(S12Src *src);
    void pixel16_to_rgb(int *r, int *g, int *b, unsigned short v);
};
#include "../../types/vec8.h"
struct S12Tab {
    int f0;
    int n;
    int cap;
    S12TabEnt *ents;
    int pad10;
    char lom_gap_0[4]; int lim;
    int go(int val, int idx, S12Vec8 *v);
};
#include "../../types/rec8.h"
struct __attribute__((aligned(8))) S12Sub2 {
    char p[0xc];
    char lom_gap_0[12]; int f0c;
    int imp_player_frame_count();
    void imp_player_set_sequence(int);
    void imp_player_step_frame();
    void f49cd80(int, int, int, int, int);
};
struct S12Pl {
    char p[0x28];
    S12Sub2 *f28;
    char q[0x15c8 - 0x2c];
    int f15c8;
    int f15cc;
};
struct S12Tsp : Entity {
    int f50c1c0(int a, int b, int c);
    S12Sub *map_get();
    void f4166d0(int, int);
    void f4f6890(int, int, int);
    int f50c7f0();
    int f50c980();
    int f50f790();
};
struct S12City : Entity {
    int f451370(int a, int b, int c);
    S12Sub *map_get();
    void f4166d0(int, int);
};
#include "../../types/rgb6.h"
#include "../../types/player43c.h"
struct TableB9 : EntityTable {
    void f4f5d20();
    void f4f76b0();
    int load_a(void *fp, int append, int tail);
    Entity *load_b(void *fp);
    int load_c(void *fp, int append);
    int load_d(void *fp, unsigned a, lom_svpay b);
};
struct SlotQ {
    int f521fc0();
    int unit_get_special_effect(int);
    void unit_set_special_effect(int, int);
    void f522000(int *, int *);
    void f527d00(int, lom_iptr);
    void unit_get_attr_total(lom_iptr, int *);
    int f528320(int);
    void * f529180();
};
struct BldB9 : Entity { void f4485c0(); void f4473e0(); void f4476c0(); };
struct OwnQ { int army_has_prisoners(); };
struct EntR : Entity { int f522870(); void army_restore_from_prisoner(); void f41e170(int); };
struct TdB9 {
    int loaded;
    char p04[0x10];
    char lom_gap_0[12]; int count;
    char lom_gap_1[4]; char p18[8];
    char lom_gap_2[8]; int *refs;
    int lookup(int tile);
    int attr(int idx, int which);
    void init();
};
struct EntQ : Entity { int f43de80(int k); };
#include "../../types/bldg_rec17.h"
struct BldSite {
    void f43e680(int *out, int kind);
};
struct BldE {
    int f43eff0(int, int, int, int, int);
};
struct TdAlloc {
    int f00;
    char p04[4];
    int f08;
    int *f0c;
    char *f10;
    int f14;
    int *f18;
    int *f1c;
    int *f20;
    char *f24;
    char p28[4];
    int f2c;
    int f30;
    int *f34;
    int *f38;
    char p3c[0x154 - 0x3c];
    Elem10 *f154;
    void free_all();
    void f5095a0();
    int tileset_alloc(int ntiles, int nslots, int nrecs);
};
#include "../../types/building_out.h"
#include "../../types/bldg_req.h"
struct PlQ {
    void f4bfd70(int *amt);
};
struct EntC : Entity {
    int f441350(int def, int k, int *out, int mul);
    Entity *f43e7b0();
};
struct ArmyQ {
    void f411760();
};
struct SlotR {
    void unit_slot_init(int a, int b);
};
struct __attribute__((aligned(8))) S7Obj {
    int f0; char lom_gap_0[4]; int  f4;
    void imp_player_step_frame();
};
struct H7Obj {
    void f49d880();
    void imp_player_set_heading(int);
};
struct P7Obj {
    void f4b0960(int);
    void mount_sprites_set_action(int);
    void mount_sprites_set_facing(int);
};
struct Q7Obj {
    void f42dbb0(int);
};
struct Rec7 {
    void f4f1710(char *, int);
};
struct Cls4T {
    Rec7 *f4efe80(int);
};
#include "../../types/ent_slot10.h"
#include "../../types/obj_slot16.h"
