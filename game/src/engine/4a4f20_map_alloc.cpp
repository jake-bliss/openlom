#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Tb4a4f20 {
    int f4f5db0(int, int, long) __asm__("__ZN6Pool5817entity_table_initEiil");
    void f4fd6b0() __asm__("__ZN7T4fd6b018core_helper_4fd6b0Ev");
};
struct Rd4a4f20 {
    void map_view_alloc_vertex_grid() __asm__("__ZN4D2Gr26map_view_alloc_vertex_gridEv");
};
extern Rd4a4f20 g_5876d0;
struct Mp4a4f20 : Map {
    int map_alloc(int w, int h, int clr);
};
int Mp4a4f20::map_alloc(int w, int h, int clr)
{
    free_arrays(clr);
    int n = h * w;
    f08 = 0;
    cw = w;
    ch = h;
    cells_count = n;
    int sz = n * 8;
    cells = (Cell *)eng_dbg_alloc(sz, eng_dbg_file, 0x3fa, 0);
    if (cells == 0) {
        free_arrays(clr);
        return 0;
    }
    g_total_bytes = g_total_bytes + cells_count * 8;
    lh = h;
    int a = (h - 1) * w;
    lw = w;
    k78 = w - 1;
    int b = w * 2 - 1;
    int c = (h - 2) * w + 1;
    k74 = a;
    loc_count = n;
    k8c = a - 1;
    k7c = b;
    k80 = a + 1;
    k84 = c;
    k88 = w + 1;
    k90 = n - 1;
    k94 = b;
    k98 = a + 1;
    k9c = c;
    ka0 = w + 1;
    ka4 = n - 1;
    locs = (Loc *)eng_dbg_alloc(((long)(sz) / 8 * 16), eng_dbg_file, 0x3fa, 0);
    if (locs == 0) {
        free_arrays(1);
        return 0;
    }
    g_total_bytes = g_total_bytes + loc_count * 8;
    neighbours = (int *)eng_dbg_alloc(loc_count << 5, eng_dbg_file, 0x3fa, 0);
    if (neighbours == 0) {
        free_arrays(1);
        return 0;
    }
    g_total_bytes = g_total_bytes + loc_count * 4;
    int i, j;
    for (i = 0; i < loc_count; i++)
        for (j = 0; j < 8; j++)
            neighbours[i * 8 + j] = map_edge_step(i, j);
    if (map_path_alloc(200) == 0)
        return 0;
    for (i = 0; i < cells_count; i++) {
        cells[i].tile = 0;
        cells[i].vis = *(short *)((char *)this + (128));
        cells[i].elev = 0;
    }
    for (i = 0; i < loc_count; i++) {
        locs[i].flags = 0;
        locs[i].head = 0;
    }
    if (clr != 0) {
        if (((Tb4a4f20 *)&table)->f4f5db0(loc_count / 4 + 200, 200, (long)this) == 0)
            return 0;
    } else {
        ((Tb4a4f20 *)&table)->f4fd6b0();
    }
    g_5876d0.map_view_alloc_vertex_grid();
    return 1;
}
