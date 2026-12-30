#pragma once
struct G8Gst {
    void f4869d0(int v) __asm__("__ZN6G5GsAE20net_pop_unit2_4869d0Ei");
    int player_apply_set_data(int *p);
    int player_apply_set_name(int *p);
    int army_apply_stealth_mode(int *p);
    void f4c1e80(int a, int b);
    void army_send_execute_prisoners(int a, int b);
    void f416400(int a) __asm__("__ZN4Self14army_tu_416400Ei");
    void f47c570(void *s, int z) __asm__("__lom_abi_65d8558cfc");
    G8Ent *f482ac0(int id, int z) __asm__("__ZN9GameState4findEii");
    int *f485080(int id, int mask) __asm__("__ZN9GameState11lookup_armyEii");
};
