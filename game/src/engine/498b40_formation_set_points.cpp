#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
void G6Sl::formation_set_points(G6Ev *src, int cnt)
{
    n = cnt;
#ifdef __LP64__
    const int *s = (const int *)src;
    for (int i = 0; i < cnt; i++) {
        lom_cst(8, &(e[i].a),  (s[i * 2]));
        lom_cst(8, &(e[i].b),  (s[i * 2 + 1]));
    }
#else
    memcpy(e, src, cnt * 8);
#endif
}
