#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
struct G10Ang {
#ifdef __LP64__
    void *p0;
#else
    int p0;
#endif
    float v;
    float imp_angle_get();
};
float G10Ang::imp_angle_get()
{
    return v;
}
