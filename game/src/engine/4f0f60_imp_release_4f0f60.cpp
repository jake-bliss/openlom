#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
#include "../../include/lom/stride.h"
#ifdef __LP64__
#define IMG_ID (((LomImgRec *)this)->img)
#define IMG_KIND (((LomImgRec *)this)->kind)
#else
#define IMG_ID a4
#define IMG_KIND a8
#endif
void G10Ev::f4f0f60()
{
    G8Ob *o = ((G8Im *)&imp_table)->graphic_get_imp(IMG_ID);
    if (o != 0) {
        o->imp_free();
        IMG_KIND = -1;
        ((G8Ra *)&g_584ae8)->f4f6670(o);
    }
}
