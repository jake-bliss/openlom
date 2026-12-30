#include "../../include/lom/unit.h"
#include "../../include/lom/types/spr_obj.h"
#include "../../include/lom/types/city_slot.h"
extern char eng_dbg_file[];
void *__stdcall eng_dbg_alloc(int, const char *, int, int);
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");
#include "../../include/lom/game/records/Holder6.h"
#include "../../include/lom/game/records/City.h"
void City::city_set_6c(int v)
{
    slots[0].f1c += v;
    f6c = v;
}
