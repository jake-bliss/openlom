#pragma once
struct J2Tm : E2Tm {
    int region_map_wrapped_neighbor(int pos, int dir) __asm__("__ZN4G9Tm27region_map_wrapped_neighborEii");
    void region_map_auto_assign_regions();
};
