#include "../../include/lom/unit.h"
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/view_cam.h"
struct __attribute__((aligned(8))) G3DLight : ViewCam {
    void f469b10(float *) __asm__("__ZN6G3KCam20camera_project_pointEPf");
    void light_offset_pos(float *v);
};
void G3DLight::light_offset_pos(float *v)
{
    f469b10(v);
    v[3] = (float)f1a4 + v[3];
    v[4] = (float)f1a8 + v[4];
}
