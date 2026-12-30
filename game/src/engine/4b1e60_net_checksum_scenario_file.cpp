#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int __stdcall net_checksum_scenario_file(int *p1, int *p2, int p3)
{
    int sum = 0;
    int r = 0;
    int len = 0;
    void *fp = f539610(net_get_scenario_path(), str_fopen_rb);
    if (fp != 0) {
        len = f548e10(f548ec0(fp));
        char *buf = (char *)eng_dbg_alloc(len, eng_dbg_file, 0x3fa, 0);
        eng_fread(buf, 1, len, fp);
        int i = 0;
        if (0 < len) {
            do {
                sum += (unsigned char)buf[i];
                i++;
            } while (i < len);
        }
        if (buf != 0)
            eng_dbg_free(buf, eng_dbg_file, 0x3f6, 0);
        eng_free(fp);
    }
    switch (p3) {
    case 0:
        if (*p1 == len && *p2 == sum)
            r = 1;
        g_583ad4 = len;
        net_file_checksum = sum;
        break;
    case 1:
        g_583ad4 = len;
        net_file_checksum = sum;
        r = 1;
        break;
    }
    *p1 = len;
    *p2 = sum;
    return r;
}
