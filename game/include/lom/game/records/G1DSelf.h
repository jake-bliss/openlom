#pragma once
struct G1DSelf {
    char p[0x1c];
    char lom_gap_0[20]; G1DNode *head;
    int f20;
    char lom_gap_1[4]; unsigned f24;
    char lom_gap_2[4]; char q[0x48 - 0x28];
    char lom_gap_3[8]; int f48;
    G1DNode *art_list_create_artifact(int type);
    int art_list_remove_artifact(int key);
    int art_list_can_wield(int *p);
    G1DNode *art_list_find_by_key(int key);
    G1DOwner *f521e00() __asm__("__ZN5G11Id20unit_type_get_recordEv");
    struct G1DCls4 *f529180() __asm__("__ZN5G12Sl7f529180Ev");
    int art_list_set_wielded(int a, int b, int key, int mode);
    G1DNode *f428bf0(int key) __asm__("__ZN6G1DS1124art_list_find_by_key_altEi");
    void f428770(int key) __asm__("__ZN1S1fEi$43292ff0");
    void art_list_push_node(G1DNode *n);
};
