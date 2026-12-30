#include "../../include/lom/unit.h"
#include <math.h>
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/view_cam.h"
struct __attribute__((aligned(8))) G3DDir : ViewCam {
    void light_set_dir_normalized(float a, float b, float c);
};
void G3DDir::light_set_dir_normalized(float a, float b, float c)
{
    float l = (float)sqrt(a * a + b * b + c * c);
    field_58 = a / l;
    field_5c = b / l;
    field_60 = c / l;
}
