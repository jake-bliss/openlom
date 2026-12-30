#pragma once

#include "../binds.h"
#ifndef LOM_ENTITY_VSLOT12_SYM
#define LOM_ENTITY_VSLOT12_SYM __asm__("__ZN6Entity7vslot12Ev")
#endif

struct Map;
struct ArmyUnit;

struct EntityBase {
    ~EntityBase(); virtual void scalar_dtor_slot(unsigned) LOM_BIND_0;                           
    virtual void vslot1() LOM_BIND_1;
    virtual void vslot2() LOM_BIND_2;
    virtual void vslot3() LOM_BIND_3;
    virtual void vslot4() LOM_BIND_4;
    virtual void vslot5() LOM_BIND_5;
    virtual void vslot6() LOM_BIND_6;
    virtual void on_place() LOM_BIND_7;                     
    virtual int write(void *fp) LOM_BIND_8;                 
    virtual int read(void *fp) LOM_BIND_9;                  
    virtual void vslot10() LOM_BIND_10;
    virtual void vslot11() LOM_BIND_11;
    virtual void vslot12() LOM_ENTITY_VSLOT12_SYM;
    virtual void vslot13() LOM_BIND_12;
    virtual int vslot14() LOM_BIND_13;
    virtual Entity *get_link() LOM_BIND_14;                  
    virtual void vslot16() LOM_BIND_15;
    virtual void vslot17() LOM_BIND_16;
    virtual void vslot18() LOM_BIND_17;
    virtual int vslot19() LOM_BIND_18;
    void vslot1_direct(int a, int b) __asm__("__ZN7Holder66vslot1Eii");
    int class_id;                                
    char lom_gap_0[4]; int f08; char lom_gap_1[4]; int  pos_x; char lom_gap_2[4]; int  pos_y;                           
    char lom_gap_3[4]; union { char p14[4]; int f14; }; char lom_gap_3b[4];
    int f18; char lom_gap_4[4]; int location;                                
    char lom_gap_5[4]; int f20; char lom_gap_6[4]; int  f24;                                
    char lom_gap_7[4]; int id;                                      
    char lom_gap_8[4]; union { char p2c[4]; int f2c; };
    char lom_gap_9[4]; unsigned flags;                              
    char lom_gap_10[4]; union { char p34[0x3c - 0x34]; unsigned char f34; };
    char lom_gap_11[8]; Entity *next;                                
    struct EntityTable *table;                   
};

struct Entity : EntityBase {
    unsigned char flags_b0() const { return *(const unsigned char *)&flags; }
    Entity *city_army;
    int owner;
    __attribute__((always_inline)) struct ArmyUnit &army() { return *(struct ArmyUnit *)this; }
    __attribute__((always_inline)) struct BattleFigure &figure() { return *(struct BattleFigure *)this; }
    __attribute__((always_inline)) ArmyUnit *&stationed_army() { return *(ArmyUnit **)&owner; }
    void __ZN6Holder1fEi$147de341(int) __asm__("__ZN6Holder1fEi$147de341");
    void army_zero64() __asm__("__ZN4Army11army_zero64Ev");
    void army_helper_45a260(int, int, int, int, int *, int *) __asm__("__ZN4Self18army_helper_45a260EiiiiPiS0_");
    int building_find_child_of_type_alt(int) __asm__("__ZN4Self31building_find_child_of_type_altEi");
    int building_check_upgrade_cost(void **, int, int, int) __asm__("__ZN4Self27building_check_upgrade_costEPP3Reciii");
    void vslot16_call(int *) __asm__("__ZN7Holder67vslot16EPi");
    void building_annexes_set_owner(int) __asm__("__ZN4Self26building_annexes_set_ownerEi");
    void bldg_link_43d490(void *) __asm__("__ZN4Self16bldg_link_43d490EP6Entity");
    void bldg_get44_446e90() __asm__("__ZN4Self17bldg_get44_446e90Ev");
    void *cls4_helper_4f0fa0(int) __asm__("__ZN4Self18cls4_helper_4f0fa0Ei");
    void city_tu_450490() __asm__("__ZN7V45049014city_tu_450490Ev");
    void *army_helper_523530(int) __asm__("__ZN4Self18army_helper_523530Ei");
    void cls9_tu_4aec10() __asm__("__ZN8C94aec1014cls9_tu_4aec10Ev");
    void missile_jitter_heading() __asm__("__ZN7T4adc7022missile_jitter_headingEv");
    float cls7_tu_47ced0(int) __asm__("__ZN5Ob47c14cls7_tu_47ced0Ei");
    Map *map_get() __asm__("__ZN4G9Ct7map_getEv");
    void city_annexes_set_owner(int) __asm__("__ZN4Self22city_annexes_set_ownerEi");
    int city_tu_4517e0() __asm__("__ZN7T4517e014city_tu_4517e0Ev");
    int army_flag_bit11_407d80() __asm__("__ZN4G1BT22army_flag_bit11_407d80Ev");
    int f4c1cf0_2() __asm__("__ZN5G8Ent16army_is_prisonerEv");
    void army_play_speech(int) __asm__("__ZN7A41ed8016army_play_speechEi");
    int combat_unit_blocked_flags_407d50() __asm__("__ZN4G1BT32combat_unit_blocked_flags_407d50Ev");
    void *ui_find_first_active_431160(int) __asm__("__ZN16G2aSlotArr43116027ui_find_first_active_431160Ei");
    int obj_522f00() __asm__("__ZN4Q52210obj_522f00Ev");
    int army_helper_522f20() __asm__("__ZN7C522f2018army_helper_522f20Ev");
    int army_helper_523040() __asm__("__ZN5SlotZ18army_helper_523040Ev");
    int imp_sync() __asm__("__ZN4D2Rj8imp_syncEv");
    int unit_type_get_shadow_imp() __asm__("__ZN5SlotZ24unit_type_get_shadow_impEv");
    int unit_type_get_death_imp() __asm__("__ZN5SlotZ23unit_type_get_death_impEv");
    void army_exit_site() __asm__("__ZN8G1CArmyC14army_exit_siteEv");
    void *ui_find_first_active_431160_3(int) __asm__("__ZN16G2aSlotArr43116027ui_find_first_active_431160Ei");
    int tsprite_all_ready() __asm__("__ZN1T17tsprite_all_readyEv");
    void vslot7_call() __asm__("__ZN7Holder66vslot7Ev");
    void building_get_info() __asm__("__ZN4Self17building_get_infoEv");
    void go() __asm__("__ZN2Bv2goEv");
    int bldg_switch_447360(int) __asm__("__ZN4Self18bldg_switch_447360Ei");
    void obj_reset_4f5960() __asm__("__ZN5G10Rt16obj_reset_4f5960Ev");
    unsigned army_flag_bit10_407d60_2() __asm__("__ZN4G1BT17army_is_retreatedEv");
    void tsprite_instantiate_dungeon_army() __asm__("__ZN4Self32tsprite_instantiate_dungeon_armyEv");
    lom_uptr tsprite_query_map_file() __asm__("__ZN4Self22tsprite_query_map_fileEv");
    int tsprite_50f7b0(int *) __asm__("__ZN7T50f7b014tsprite_50f7b0EPi");
    int cls4_helper_4f0e70() __asm__("__ZN7C4f0e7018cls4_helper_4f0e70Ev");
    void cls7_tu_47cc70(Entity *) __asm__("__ZN7T47cc7014cls7_tu_47cc70EP5ArmyA");
    int bldg_tu_43e820_4(lom_iptr *, int, int, Entity *) __asm__("__ZN4Self27building_check_upgrade_costEPP3Reciii");
    int city_check_building_cost(lom_iptr *, int, int, Entity *) __asm__("__ZN7T44ede024city_check_building_costEPP5Rec44iii");
    int building_check_build_cost(lom_iptr *, int, int, int, Entity *) __asm__("__ZN4Self25building_check_build_costEPP3Reciiil");
    void army_turn_toward(int) __asm__("__ZN5ArmyH16army_turn_towardEi");
    void army_tu_4193e0_2(unsigned) __asm__("__ZN5ArmyH16army_turn_towardEi");
    void army_get_group_info(int *, int *, char *, char *) __asm__("__ZN4G6Xx19army_get_group_infoEPiS0_PcS1_");
    lom_uptr army_helper_523530_2(int) __asm__("__ZN4Self18army_helper_523530Ei");
    void vslot6_call(int) __asm__("__ZN7Holder66vslot6Ei");
    int army_flag29_506100_2() __asm__("__ZN5G11Af25army_is_moving_stealthilyEv");
    int army_tu_420490_2() __asm__("__ZN4Self34army_visibility_for_current_playerEv");
    int vslot2_call(int, int) __asm__("__ZN7Holder66vslot2Eii");
    int vslot1_call(int, int) __asm__("__ZN7Holder66vslot1Eii");
    int vslot18_call(int *) __asm__("__ZN7Holder67vslot18EPi");
    int vslot6_call_2(int) __asm__("__ZN7Holder66vslot6Ei");
    void fn_4f5a90(int) __asm__("__ZN7Q4f5a909fn_4f5a90Ei");
    void __ZN6Holder1fEi$51f95caa(int) __asm__("__ZN6Holder1fEi$51f95caa");
    int bldg_findcity_43dd80_2() __asm__("__ZN4Self19building_find_childEv");
    Entity *building_get_city() __asm__("__ZN4Self17building_get_cityEv");
    int building_check_hire_cost(int, int, int *, int) __asm__("__ZN4Self24building_check_hire_costEiiPii");
    int *bldg_tu_446be0(int *) __asm__("__ZN4Self14bldg_tu_446be0EPi");
    void f4473e0() __asm__("__ZN5BldB97f4473e0Ev");
    void f4476c0() __asm__("__ZN5BldB97f4476c0Ev");
    void bldg_tu_447b00() __asm__("__ZN6BldgPr14bldg_tu_447b00Ev");
    void f4485c0() __asm__("__ZN5BldB97f4485c0Ev");
    void bldg_helper_448870() __asm__("__ZN4Self18bldg_helper_448870Ev");
    void bldg_helper_448a60() __asm__("__ZN4Self18bldg_helper_448a60Ev");
    void building_holy_gateway_effect(int) __asm__("__ZN4Self28building_holy_gateway_effectEi");
    void bldg_helper_448e40(int) __asm__("__ZN4Self18bldg_helper_448e40Ei");
    void vslot17_call_2(void *) __asm__("__ZN7Holder67vslot17EP2Dc");
    void fn_4f68b0_2(int, int, int, void *) __asm__("__ZN4Self11entity_drawEjjiP2Pr");
    int *imp_player_get_surface() __asm__("__ZN4G6Sw22imp_player_get_surfaceEv");
    void tsprite_run_setup_proc() __asm__("__ZN4Self22tsprite_run_setup_procEv");
    lom_uptr tsprite_query_tileset_name() __asm__("__ZN4Self26tsprite_query_tileset_nameEv");
    lom_uptr unit_type_eval_death_imp_file(int) __asm__("__ZN4Self29unit_type_eval_death_imp_fileEi");
    lom_uptr army_helper_523620(int) __asm__("__ZN4Self18army_helper_523620Ei");
    int vslot16_call_4(int *) __asm__("__ZN7Holder67vslot16EPi");
    void city_set_building_initiates(int, int) __asm__("__ZN7T451d3027city_set_building_initiatesEii");
    int vslot3_call_2(int *) __asm__("__ZN7Holder66vslot3EPi");
    void f49cc80(void *) __asm__("__ZN4G6Sw7f49cc80EPi");
    int core_helper_49d6a0(int, int) __asm__("__ZN4Self18core_helper_49d6a0Eii");
    void cls9_tu_4ad0e0(int) __asm__("__ZN7A4ad0e014cls9_tu_4ad0e0Ei");
    void cls9_tu_4ad1a0(int) __asm__("__ZN3C9X14cls9_tu_4ad1a0Ei");
    int bldg_set_43f4e0(int, int) __asm__("__ZN4Self15bldg_set_43f4e0Eii");
    unsigned tsprite_50c980() __asm__("__ZN7T50c98014tsprite_50c980Ev");
    void release5() __asm__("__ZN4D2Ri8release5Ev");
    void f4f5b70_call(int) __asm__("__ZN6Holder1fEi$147de341");
    void f4f5b30_call(int) __asm__("__ZN6Holder1fEi$51f95caa");
};

#ifdef __LP64__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
static_assert(__builtin_offsetof(EntityBase, f14) == 40 && __builtin_offsetof(EntityBase, f18) == 48, "");
static_assert(sizeof(EntityBase) == 136 && __builtin_offsetof(EntityBase, table) == 128 && __builtin_offsetof(Entity, city_army) == 136 && sizeof(Entity) == 152, "");
static_assert(__builtin_offsetof(Entity, owner) == 144 && sizeof(ArmyUnit *) == 8, "");
#pragma clang diagnostic pop
#endif
