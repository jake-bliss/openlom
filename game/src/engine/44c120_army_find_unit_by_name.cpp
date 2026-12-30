#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/army/army_item.h"
#include "../../include/lom/uslot.h"
extern "C" int strcmp(const char *, const char *);
#pragma intrinsic(strcmp)
int __stdcall army_find_unit_by_name(const char *name, char **outa, int *outi)
{
    for (*outa = map_entity_table.f4fbed0(0); *outa; *outa = map_entity_table.f4fbed0(*outa)) {
        char *a = *outa;
        int n = *(int *)(a + (152));
        for (int i = 0; i < n; i++) {
            char *s = USLOT(a, i);
#ifdef __LP64__
            if (*lom_uref(s, 0x14) && strcmp((char *)lom_uword(s, 0x28), name) == 0) {
#else
            if (*(int *)(s + 0x14) && strcmp(s + 0x28, name) == 0) {
#endif
                *outi = i;
                return 1;
            }
        }
    }
    *outa = 0;
    *outi = -1;
    return 0;
}
