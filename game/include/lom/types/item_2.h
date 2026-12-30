#pragma once

struct Item_2 {
    short n;
    short p2;
    char f4;
    char u;
    void barter_item_get(int *a, int *b, int *c, int *d);
    int f434680(void * bt, int a);
    int barter_item_set(char ty, int b, int c, int d);
};

struct Barter {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    int f14;
    int f18;
    char f1c;
    char f1d;
    char f1e;
    char f1f;
    int f20;
    int f24;
    Item_2 it[14];
    int barter_set_state_propose(int a);
    int barter_set_state_accept(int a);
    int barter_set_state_not_interested(int a);
    int barter_set_state_renegotiate(int a);
    int barter_set_state_cancel_renegotiate(int a);
    int barter_set_state_attack(int a, int b);
    int barter_session_cancel(int a);
    int f4339d0(int unused, int a);
    int barter_side_perceived_value(int a, int b);
    int f435440();
    void barter_enum_artifacts(GameScript *vm, int pid, unsigned tag, lom_svpay payload);
    void barter_enum_units(GameScript *vm, int pid, unsigned tag, lom_svpay payload);
    void barter_enum_items(GameScript *vm, int pid, unsigned tag, lom_svpay payload);
    int barter_add_item(int pid, int packed);
    int barter_item_quantity(int pid, int packed);
    int barter_remove_item(int pid, int packed);
    void barter_enum_spells(GameScript *vm, int pid, unsigned tag, lom_svpay payload);
    void barter_enum_armies(GameScript *vm, int pid, unsigned tag, lom_svpay payload);
    void barter_enum_cities(GameScript *vm, int pid, unsigned tag, lom_svpay payload);
    void barter_enum_buildings(GameScript *vm, int pid, unsigned tag, lom_svpay payload);
    void barter_enum_terrain_sprites(GameScript *vm, int pid, unsigned tag, lom_svpay payload);
    int barter_passive_player();
    int barter_session_start(void *s, void *t);
};
