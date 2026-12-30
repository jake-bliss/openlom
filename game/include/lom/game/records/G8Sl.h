#pragma once
struct G8Sl {
    int v[19];
    void net_option_set_min(int a, int b, int c) __asm__("__ZN4G7Lv18net_option_set_minEici");
    void net_option_set_max(int a, char b, int c) __asm__("__ZN4G7Lv18net_option_set_maxEici");
};
