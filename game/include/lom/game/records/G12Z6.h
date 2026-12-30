#pragma once
struct G12Ab;
struct G12Un48;
struct G12Z6 {
    int f00;
    int p04[5];
    int f18[1];
    void f52e9e0();
    void f52ea30();
    void sel_order_surrender();
    void sel_order_rally();
    int sel_count_own_armies();
    void sel_order_cast_breath(lom_iptr v);
    void sel_order_spit_web(lom_iptr v);
    void f52ece0(int v);
    void sel_order_move_to(int v);
    void sel_order_join_army(unsigned v);
    void f52e320(G12Un48 *a);
    void sel_order_subdue_attack(G12Un48 *a);
    void f52e500(G12Un48 *a);
    G12Ab *f52be20() __asm__("__ZN4D2Bq7bt_pickEv");
    void sel_order_aimed_attack(G12Un48 *a);
    void sel_order_berserk(G12Un48 *a);
    int f52e580();
    void f52e610(G12Un48 *a);
    void sel_order_detect_thief();
};
