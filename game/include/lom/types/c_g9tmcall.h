#pragma once

struct G9TmCall {
    int region_map_id_at_cell(int) __asm__("__ZN4G9Tm21region_map_id_at_cellEi");
    void *region_map_get_region(int) __asm__("__ZN4G9Tm21region_map_get_regionEi");
    void region_map_alloc(int, int) __asm__("__ZN4G9Tm16region_map_allocEii");
    void region_map_label_connectivity() __asm__("__ZN4G9Tm29region_map_label_connectivityEv");
    void region_map_clear_cells() __asm__("__ZN4G9Tm22region_map_clear_cellsEv");
};
