#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
void *__stdcall eng_dbg_alloc(int, const char *, int, int);
struct T4b1410 : Map {
    void z() __asm__("__ZN4G7Zz13map_path_freeEv");
    int map_path_alloc(int n);
};
int T4b1410::map_path_alloc(int n)
{
    if (n < 1)
        return 0;
    z();
    field_d4 = n;
    field_c8 = eng_dbg_alloc(n * 4, eng_dbg_file, 0x3fa, 0);
    return field_c8 != 0;
}
