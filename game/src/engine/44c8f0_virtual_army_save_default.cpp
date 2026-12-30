#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
void J1VirtUnits::virtual_army_save_default()
{
    int id = (&g_5a7d90)[local_player_record_index].state;
    sprintf(shared_string_buffer, g_5572f0, id);
    void *fp = fopen(shared_string_buffer, str_mode_wb);
    if (fp) {
        f539660(a58, 0x2a0, 1, fp);
        obj->wr(fp);
        f539660(&f54, 4, 1, fp);
        f539660(&unit_count, 4, 1, fp);
        f539660(&f50, 4, 1, fp);
        f539660(&f48, 4, 1, fp);
        fclose(fp);
    }
}
