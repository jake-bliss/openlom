#pragma once
 
struct D1Rec1k {
    int first;
    char p[0x3fc];
};
struct D1Tn {
    int f4bfd00(int a) __asm__("__ZN4G8Tn7f4bfd00Ei");
    int f4bfd10(int a) __asm__("__ZN4G8Tn7f4bfd10Ei");
    int f4bfd20(int a) __asm__("__ZN4G8Tn7f4bfd20Ei");
    int f4bfd30(int a) __asm__("__ZN4G8Tn7f4bfd30Ei");
};
struct D1Cmb {
    char p00[0x4c];
    int f4c;
    int f41f980(int a) __asm__("__ZN6ArmyGL19army_get_unit_countEi");
    int f41f990(int a) __asm__("__ZN4Self14army_tu_41f990Ei");
    D1Cmb *f485080(int id, int mask) __asm__("__ZN9GameState11lookup_armyEii");
};
extern GameScript *game_script_vm;
extern ScriptValue g_578a70;
extern ScriptValue g_578a78;
extern "C" int __cdecl f5394a0(float);
struct D1Reg {
    Entity *f485080(int id, int mask) __asm__("__ZN9GameState11lookup_armyEii");
};
struct D1Ent : Entity {
    Map *map_get() __asm__("__ZN4G9Ct7map_getEv");
    int f420890(int a) __asm__("__ZN4Self14army_tu_420890Ei");
    void f420b80(int a, int b, unsigned c, int d, int e, int f) __asm__("__ZN5ArmyW20army_order_long_moveEiiiiii");
};
