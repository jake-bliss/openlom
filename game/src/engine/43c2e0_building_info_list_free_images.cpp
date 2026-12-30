#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct __attribute__((aligned(8))) Q {
    char b[0x58];
    void a() __asm__("__ZN3B4324building_info_free_imageEv");
char lom_gap_0[48]; };
struct Self {
    void building_info_list_free_images();
};
void Self::building_info_list_free_images()
{
    for (int i = 0; i < PF(this, int, 4); i++)
#ifdef __LP64__
        PF(this, Q *, 8)[i].a();
#else
        ((Q *)(PF(this, char *, 8) + i * 0x58))->a();
#endif
}
