#include "../../include/lom/unit.h"
extern int city_mod_memory_bytes;
struct G2dCnt {
    int x;
    G2dCnt()
    {
        x = 0;
        city_mod_memory_bytes += 0x28;
    }
    ~G2dCnt() { city_mod_memory_bytes -= 0x28; }
};
G2dCnt g_5792f4;
