#pragma once

#ifndef LOM_MAP_LOC_X
#define LOM_MAP_LOC_X
#endif
#ifndef LOM_MAP_LOC_Y
#define LOM_MAP_LOC_Y
#endif
#ifndef LOM_MAP_LOAD_BUF_SYM
#define LOM_MAP_LOAD_BUF_SYM
#endif
#ifndef LOM_MAP_UPDATE_VIS_SYM
#define LOM_MAP_UPDATE_VIS_SYM
#endif
#ifndef LOM_MAP_4A5CB0_SYM
#define LOM_MAP_4A5CB0_SYM
#endif

struct ArmyUnit;
struct Entity;
struct EntityBase;

struct MapTable : EntityTable {
    void f4fd670() __asm__("__ZN5G10Lc30entity_table_remove_non_armiesEv");
    void f4f7120(void *, int, int) __asm__("__ZN7TableB96load_aEPvii");
};

struct MapTm {
    void region_map_alloc(int, int) __asm__("__ZN4G9Tm16region_map_allocEii");
};

struct Map {
    char p00[4];
    char lom_gap_0[4]; int track_vis;
    int f08; int field_c; char p0c[4];
    int wrap;
    int *neighbours;
    MapTable table;
    float f44;
    char lom_gap_f44[4]; int f48;
    char lom_gap_f48[4]; int f4c;
    char lom_gap_f4c[4]; int f50;
    char lom_gap_f50[4];
    Cell *cells;
    int cells_count;
    char lom_gap_1[4]; int cw;
    char lom_gap_2[4]; int ch;
    Loc *locs;
    int loc_count;
    int lw;
    int lh;
    char lom_gap_3[4]; int k74; int  k78; int  k7c; int  k80; int  k84; int  k88; int  k8c; int  k90; int  k94; int  k98; int  k9c; int  ka0; int  ka4;
    char lom_gap_4[4]; char pa8[0xb0 - 0xa8];
    char lom_gap_5[8]; int view_x;
    int view_y;
    int view_w;
    int view_h;
    char pc0[8]; void *field_c8; char pad_n312[8];
    int field_d4; char lom_gap_6[4]; TileDefs tiledefs;
    char pmap_tail[344]; int field_2e8; char pad_n748[324]; float ang; int idx; char pad_n1080[812]; int field_59c; int field_5a0; char pad_n1900[20];
    MapTm tm_sub;
    char pmap_tail_b[0x83c - 0xd8 - 40 - 1520 - 1];

    float &f0c() { return *(float *)((char *)this + 16); }
    int loc_x(int l) { LOM_MAP_LOC_X return l % lw; }
    int loc_y(int l) { LOM_MAP_LOC_Y return l / lw; }
    int cell_index(int x, int y);
    int loc_index(int x, int y);
    int get_tile(int x, int y);
    int tile_flags(int loc);
    unsigned loc_flags(int loc);
    int loc_step(int loc, int dir, int mask);
    void free_arrays(int clear_table);
    int load_named(lom_iptr id);
    int load_buf(void *buf, int flag) LOM_MAP_LOAD_BUF_SYM;
    void fn_4559a0();
    void clear_entities();
    int unlink(Entity *e, int loc);
    int link_loc(EntityBase *e, int loc) __asm__("__ZN3Map8link_locEP6Entityi");
    void update_vis(int old_loc, int new_loc, Entity *e) LOM_MAP_UPDATE_VIS_SYM;
    int move_entity(Entity *e, int old_loc, int new_loc);
    int find_id(int x, int y);
    int insert_entity(EntityBase *e, int loc) __asm__("__ZN3Map13insert_entityEP6Entityi");
    int loc_find_id_of_class(int loc, int cls);
    Entity *loc_find_of_class(int loc, int cls);
    Entity *loc_first_army(int loc);
    int chebyshev(int a, int b);
    float euclid(int a, int b);
    int dist_sq(int a, int b);
    int direction(int a, int b);
    int get_flagword(unsigned *out, int loc);
    int sprites_save_map_part(void *fp);
    void notify_loc(int flag);
    int has_entity(int loc);
    int id_at(int x, int y, int skip);
    int fn_4a6490(int loc, int v);
    void map_set_terrain(int x, int y, int v) LOM_MAP_4A5CB0_SYM;
    float get_f2e0();
    int fn_455c60(Entity *e);
char lom_gap_7[172]; int field_780; int field_784; char pad_n2432[68]; int field_7c0; int field_7c4; char pad_n2508[16]; int field_7d8; char pad_n2528[4]; int field_7e0; int field_7e4; char pad_n2540[4]; int field_7ec; char pad_n2548[12]; int field_7f8; unsigned int field_7fc; unsigned int field_800; char pad_n2572[4]; int *field_804; char pad_n2584[56]; 
    int map_nearest_loc_407380(int) __asm__("__ZN6G1AM7422map_nearest_loc_407380Ei");
    int map_loc_at_screen(int, int) __asm__("__ZN10MapX4a618017map_loc_at_screenEii");
    int map_loc_in_player_sight(int, int) __asm__("__ZN5G7Map23map_loc_in_player_sightEii");
    void fn_4a90b0(int) __asm__("__ZN10MapX4a90b09fn_4a90b0Ei");
    int map_nearest_free_loc(int, int) __asm__("__ZN7M4a6f6020map_nearest_free_locEii");
    void move_entity_2(void *, int, int) __asm__("__ZN3Map11move_entityEP6Entityii");
    int map_loc_occupied_by_army(int) __asm__("__ZN4G9Ct24map_loc_occupied_by_armyEi");
    void pool_tu_4f76b0() __asm__("__ZN6Pool7614pool_tu_4f76b0Ev");
    int map_centroid_flag_406b50(int) __asm__("__ZN6G1AM6C24map_centroid_flag_406b50Ei");
    int map_dist_wrap(int, int, int *, int *) __asm__("__ZN5G7Map13map_dist_wrapEiiPiS0_");
    unsigned loc_index_2(int, int) __asm__("__ZN3Map9loc_indexEii");
    void tile_flags_2(unsigned) __asm__("__ZN3Map10tile_flagsEi");
    int best_slot(unsigned, void *) __asm__("__ZN4D2Bo9best_slotEjPc");
    void touch_cells2_456fe0(int, int, int) __asm__("__ZN8G3LGridB19touch_cells2_456fe0Eiii");
    void cell_mask_edit_456670(int, int, int, int) __asm__("__ZN4G3MX21cell_mask_edit_456670Eiiii");
    float map_neighbour_avg(int, int) __asm__("__ZN6G3AMap17map_neighbour_avgEii");
    void touch_cells_456e70(int, int, int) __asm__("__ZN7G3LGrid18touch_cells_456e70Eiii");
    void f4a85f0() __asm__("__ZN5G7Map7f4a85f0Ev");
    void map_save_level(short) __asm__("__ZN5G7Map14map_save_levelEi");
    void map_rotate_view(float) __asm__("__ZN7M4a640015map_rotate_viewEf");
    void map_set_view_rect(int, int, int, int) __asm__("__ZN5G7Map17map_set_view_rectEiiii");
    void f4a8540() __asm__("__ZN5G7Map7f4a8540Ev");
    void fn_4a4be0(lom_iptr) __asm__("__ZN4MapY9fn_4a4be0El");
    void f4aaf50(int, int, int) __asm__("__ZN5G7Map7f4aaf50Eiii");
    void f4a9ad0() __asm__("__ZN5G7Map7f4a9ad0Ev");
    void f4a8580(int) __asm__("__ZN5G7Map7f4a8580Ei");
    int map_build_combat_map() __asm__("__ZN6J2Bolt20map_build_combat_mapEv");
    void map_mark_retreat_rect(int, int, int, int, int, int, int) __asm__("__ZN7G3KGrid21map_mark_retreat_rectEiiiiiji");
    void map_or_loc_flags_if_masked(unsigned, unsigned) __asm__("__ZN5G7Map26map_or_loc_flags_if_maskedEjj");
    void map_update_terrain_ambience() __asm__("__ZN11D3Wld47af5027map_update_terrain_ambienceEv");
    int map_nearest_free_loc_2(int, unsigned) __asm__("__ZN7M4a6f6020map_nearest_free_locEii");
    void map_marks() __asm__("__ZN4E2Mk9map_marksEv");
    void f4aac90() __asm__("__ZN4G7Mc7f4aac90Ev");
    void sprite_zorder_draw_all(int) __asm__("__ZN5G7ZSl22sprite_zorder_draw_allEi");
    int map_loc_free_for_terrain_mask(int, int) __asm__("__ZN4G9Ct29map_loc_free_for_terrain_maskEij");
    int best_slot_2(int, void *) __asm__("__ZN4D2Bo9best_slotEjPc");
    void view_draw_tile_outline(int, int, int) __asm__("__ZN7M45420022view_draw_tile_outlineEiii");
    int map_loc_blocked(int) __asm__("__ZN7M4a83b015map_loc_blockedEi");
    void get_flagword_2(unsigned *, int) __asm__("__ZN3Map12get_flagwordEPji");
    int go(int, int) __asm__("__ZN5G1AM72goEij");
    int army_nearest_retreat_loc(Entity *) __asm__("__ZN6G1AM7324army_nearest_retreat_locEP6Entity");
    int army_nearest_loc_4072f0_2(void *) __asm__("__ZN6G1AM7324army_nearest_retreat_locEP6Entity");
    int combat_cone_cell(int, int, int, int *, int *) __asm__("__ZN4G1BT16combat_cone_cellEiiiPiS0_");
    ArmyUnit *loc_find_of_class_2(int, int) __asm__("__ZN3Map17loc_find_of_classEii");
    int map_search_rings_for_free_loc(int, int) __asm__("__ZN4D4Ct29map_search_rings_for_free_locEij");
    int ct_ring(int, int, int) __asm__("__ZN4E2Rg7ct_ringEiji");
    void insert_entity_2(void *, int) __asm__("__ZN3Map13insert_entityEP6Entityi");
    void f4c10e0() __asm__("__ZN4G8Tn7f4c10e0Ev");
    void f52c720(int) __asm__("__ZN4G12Z7f52c720Ei");
    void f4bbf80(int, int, int) __asm__("__ZN4G8Tn7f4bbf80Eiii");
    void tick_alarm_list_clear() __asm__("__ZN8G1BListA21tick_alarm_list_clearEv");
    void turn_alarm_list_clear() __asm__("__ZN8G1BListB21turn_alarm_list_clearEv");
    void event_alarm_list_clear() __asm__("__ZN8G1BListC22event_alarm_list_clearEv");
    void f40e220() __asm__("__ZN8G1CListA7f40e220Ev");
    void champion_brain_list_clear() __asm__("__ZN8G1CListC25champion_brain_list_clearEv");
    void polymorph_table_clear() __asm__("__ZN5G12LC21polymorph_table_clearEv");
    void f4ef2e0() __asm__("__ZN4G9Nl7f4ef2e0Ev");
    void region_map_free() __asm__("__ZN4G9Tm15region_map_freeEv");
    void time_place_unit_481020(Entity *) __asm__("__ZN10D3Pl48102022time_place_unit_481020EP11D3Ent481020");
    void map_read_cells(void *, int) __asm__("__ZN5G7Map14map_read_cellsEPii");
    void fn_4a4be0_2(char *) __asm__("__ZN4MapY9fn_4a4be0El");
    int map_midpoint_loc(int, int) __asm__("__ZN5G7Map16map_midpoint_locEii");
    float __ZN1S1fEii$eabe2646(int, int) __asm__("__ZN1S1fEii$eabe2646");
    int f4edca0(int, int, int) __asm__("__ZN4G9Ct7f4edca0Eiii");
    void scenario_flags_reset() __asm__("__ZN4G9Fl20scenario_flags_resetEv");
    void player_set_leader_unit_type(int) __asm__("__ZN4G8Tn27player_set_leader_unit_typeEi");
    void fn_4a4be0_3(void *) __asm__("__ZN4MapY9fn_4a4be0El");
    void player_find_leader_slot(int *, int *) __asm__("__ZN10E2Tn4bbb7023player_find_leader_slotEPiS0_");
    int f524340(int, int) __asm__("__ZN7G12Pool7f524340Eii");
    void nop_5047d0(const char *) __asm__("__ZN4G10N10nop_5047d0Ei");
    int map_loc_is_explored(int, int) __asm__("__ZN5G7Map19map_loc_is_exploredEii");
    int map_adjacent(int, int) __asm__("__ZN4MapD12map_adjacentEii");
    int map_in_view(int) __asm__("__ZN5MapB411map_in_viewEi");
    int map_fit_terrain_to_elevation(int, int) __asm__("__ZN4MapT28map_fit_terrain_to_elevationEii");
    void map_set_elevation(int, int, float) __asm__("__ZN7M4a59d017map_set_elevationEiif");
    void fn_4a6600(void *, int, int) __asm__("__ZN4MapV9fn_4a6600EPfii");
    void core_helper_4a9220(int, int, int, int) __asm__("__ZN5Mp4a918core_helper_4a9220Eiiii");
    void tsprite_mask_flags(int, int) __asm__("__ZN5MapB618tsprite_mask_flagsEij");
    int map_check_line_of_sight(int, float, int, float, float) __asm__("__ZN4E4Ls23map_check_line_of_sightEififf");
    float map_height_at(float, float) __asm__("__ZN4Self13map_height_atEff");
    void army_helper_457b00() __asm__("__ZN7T457b0018army_helper_457b00Ev");
    void unlink_2(Entity *, int) __asm__("__ZN3Map6unlinkEP6Entityi");
    void map_get_loc_flags_xy(unsigned *, int, int) __asm__("__ZN5MapB520map_get_loc_flags_xyEPjii");
    void fn_4a6600_2(float *, int, int) __asm__("__ZN4MapV9fn_4a6600EPfii");
    void fn_4a6700(float *, int, int, void *) __asm__("__ZN4MapW9fn_4a6700EPfiiPv");
    int map_edge_step(int, int) __asm__("__ZN5MapB213map_edge_stepEii");
    int map_path_alloc(int) __asm__("__ZN7T4b141014map_path_allocEi");
    int best_slot_3(int, Entity *) __asm__("__ZN4D2Bo9best_slotEjPc");
    void fn_4a6700_2(void *, int, int, void *) __asm__("__ZN4MapW9fn_4a6700EPfiiPv");
    int map_nearest_free_loc_3() __asm__("__ZN7M4a6f6020map_nearest_free_locEii");
    int map_find_free_loc_spiral() __asm__("__ZN5MapQL24map_find_free_loc_spiralEijii");
    void tile_flags_3(int) __asm__("__ZN3Map10tile_flagsEi");
    int insert_obj(void *, int) __asm__("__ZN3Map13insert_entityEP6Entityi");
    int move_obj(void *, int, int) __asm__("__ZN3Map11move_entityEP6Entityii");
    int unlink_obj(void *, int) __asm__("__ZN3Map6unlinkEP6Entityi");
    float f4a5210_call(int, int) __asm__("__ZN1S1fEii$eabe2646");
    unsigned f4a4c50(int) __asm__("__ZN3Map9loc_flagsEi");
    int f4a8300(int, int) __asm__("__ZN3Map20loc_find_id_of_classEii");
};

#ifdef __LP64__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
static_assert(__builtin_offsetof(Map, f08) == 12, "");
static_assert(__builtin_offsetof(Map, table) == 40, "");
static_assert(__builtin_offsetof(Map, lw) == 196, "");
static_assert(__builtin_offsetof(Map, lh) == 200, "");
static_assert(__builtin_offsetof(Map, tm_sub) == 1920, "");
#pragma clang diagnostic pop
#endif
