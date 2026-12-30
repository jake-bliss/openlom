#pragma once

struct E3Ch;
struct Vd;

struct G12Sl {
    int unit_get_attr_total(int, int *) __asm__("__ZN5G12Sl19unit_get_attr_totalElPi");
    int f525fc0() __asm__("__ZN5G12Sl7f525fc0Ev");
    Vd * unit_get_figure_group() __asm__("__ZN5G12Sl21unit_get_figure_groupEv");
    int unit_is_leader() __asm__("__ZN5G12Sl14unit_is_leaderEv");
    int unit_get_sight_radius() __asm__("__ZN5G12Sl21unit_get_sight_radiusEv");
    int unit_health_percent() __asm__("__ZN5G12Sl19unit_health_percentEv");
    int unit_get_special_effect(int) __asm__("__ZN5G12Sl23unit_get_special_effectEi");
    void unit_set_special_effect(int, int) __asm__("__ZN5G12Sl23unit_set_special_effectEii");
    void army_helper_5284c0(int *, int *, int *, int *) __asm__("__ZN4Self18army_helper_5284c0EPiS0_S0_S0_");
    E3Ch * f529180() __asm__("__ZN5G12Sl7f529180Ev");
};
