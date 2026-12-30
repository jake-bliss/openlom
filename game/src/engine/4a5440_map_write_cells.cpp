#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int G7Map::map_write_cells(int *fp)
{
    int v = 8;
    if (fp == 0)
        return 0;
    (LOM_UNSHIFTED("src/eng/4a5440_map_write_cells.cpp:7: io: file image of 4 bytes holds pointers (8 native)"), eng_fwrite(&cw, 4, 1, fp));
    eng_fwrite(&ch, 4, 1, fp);
    eng_fwrite(&v, 4, 1, fp);
    int i = 0;
    if (0 < cells_count) {
        do {
#ifdef __LP64__
            {
                int row[128];
                for (int j = 0; j < 64; j++) {
                    int k = i + j;
                    row[j * 2] = 0;
                    row[j * 2 + 1] = 0;
                    if (k < cells_count) {
                        ((short *)row)[j * 4] = cells[k].tile;
                        ((short *)row)[j * 4 + 1] = cells[k].vis;
                        ((float *)row)[j * 2 + 1] = cells[k].elev;
                    }
                }
                eng_fwrite(row, 0x200, 1, fp);
            }
#else
            eng_fwrite((char *)cells + i * 8, 0x200, 1, fp);
#endif
            ((GameStateB9 *)&g_state)->f487730(fp);
            i += 0x40;
        } while (i < cells_count);
    }
    return 1;
}
