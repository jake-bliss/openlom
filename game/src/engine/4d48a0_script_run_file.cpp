#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
void G9Lx::script_run_file(const char *name)
{
    char msg[400];
    char buf[10000];
    int opened = 0;
    if (f88 != 0 && f868 == 0) {
        opened = 1;
        f868 = f539610(f764, "ab");
    }
    G9Fr fr(name, 3, buf, 10000, 2);
    char *data = fr.data;
    int size = fr.size;
    if (fr.state == 1) {
        f53a090(msg, "%s run - file not found", name);
        script_raise_error_message(msg);
        size = opened;
        data = 0;
    }
    if (data) {
        if (gs_checksum_enabled) {
            for (int i = 0; i < size; i++)
                script_checksum += data[i];
        }
        g_5d3818.script_cipher_descramble(data, size);
        f874 = LOM_P2I(name);
        f4d4a10((unsigned *)data);
        f874 = 0;
        f6c = f70;
    }
    if (opened && f868) {
        f5394d0(f868);
        f868 = 0;
    }
}
