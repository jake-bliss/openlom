#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int G7Map::map_read_cells(int *fp, int clr)
{
    int n;
    if (fp == 0)
        return 0;
    (LOM_UNSHIFTED("src/eng/4a52e0_map_read_cells.cpp:7: io: file image of 4 bytes holds pointers (8 native)"), eng_fread(&cw, 4, 1, fp));
    (LOM_UNSHIFTED("src/eng/4a52e0_map_read_cells.cpp:8: io: file image of 4 bytes holds pointers (8 native)"), eng_fread(&ch, 4, 1, fp));
    if (f4a4f20(cw, ch, clr) == 0)
        return 0;
    eng_fread(&n, 4, 1, fp);
    int i = 0;
    if (0 < cells_count) {
        do {
#ifdef __LP64__
            {
                int row[128];
                if (n != 8)
                    return 0;
                eng_fread(row, 0x200, 1, fp);
                for (int j = 0; j < 64; j++) {
                    int k = i + j;
                    if (k < cells_count) {
                        cells[k].tile = ((short *)row)[j * 4];
                        cells[k].vis = ((short *)row)[j * 4 + 1];
                        cells[k].elev = ((float *)row)[j * 2 + 1];
                    }
                }
            }
#else
            eng_fread((char *)cells + i * 8, n << 6, 1, fp);
#endif
            ((GameStateB9 *)&g_state)->f487730(fp);
            i += 0x40;
        } while (i < cells_count);
    }
    return 1;
}
