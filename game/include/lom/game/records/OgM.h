#pragma once
struct OgM {
    int f43c360(int a, int b, int c, int d) __asm__("__ZN4Self14bldg_tu_43c360Eiiii");
    lom_iptr f43d300(int a, int b, int c) __asm__("__ZN8Rec20Arr26building_requirements_findEiii");
    int f43d360(OgE32 *e) __asm__("__ZN4Self25building_requirements_setEP3E32");
    void f443eb0(GameScript *vm, int a) __asm__("__ZN4Self28building_info_set_data_fieldEli");
    int *f446be0(int *t) __asm__("__ZN4Self14bldg_tu_446be0EPi");
    int *f446d50(int *t) __asm__("__ZN4Self29building_get_max_training_expEPi");
    void f451ba0(int a) __asm__("__ZN4City11city_set_6cEi");
    void f443ed0(GameScript *vm, int a) __asm__("__ZN4Self28building_info_get_data_fieldEli");
    void f420b80(int a, int b, int c, int d, int e, int f);
    int f43c1c0(int a) __asm__("__ZN6Pool5824building_info_list_allocEi");
    int f43d230(int a) __asm__("__ZN6Pool2027building_requirements_allocEi");
    void f43dd50() __asm__("__ZN4Self29building_destroy_with_annexesEv");
    int f43de50() __asm__("__ZN4Bldg12bldg_get_f80Ev");
    int f43de60() __asm__("__ZN4Bldg14bldg_is_kind13Ev");
    int f443280() __asm__("__ZN4Self28building_is_controlled_annexEv");
    Entity *f43e7b0() __asm__("__ZN4Self17building_get_cityEv");
    int f441350(int a, int b, int *r, int c) __asm__("__ZN4Self24building_check_hire_costEiiPii");
    void f441570(int a, int b, int *r) __asm__("__ZN3LfK30unit_type_get_maintenance_costEiiPi");
    void f4416d0(GameScript *vm, unsigned tag, lom_svpay p);
    void f441830(GameScript *vm, unsigned tag, lom_svpay p);
    void f441790(GameScript *vm, unsigned tag, lom_svpay p);
};
