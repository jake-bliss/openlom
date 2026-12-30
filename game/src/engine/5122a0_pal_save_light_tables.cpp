#include "../../include/lom/unit.h"
extern "C" void *f539610(const char *, const char *);
extern "C" int f539660(const void *, int, int, void *);
extern "C" void f5394d0(void *);
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
#include "../../include/lom/direct.h"
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/view_cam.h"
struct __attribute__((aligned(8))) G11Ls : ViewCam {
    int pal_save_light_tables(const char *name);
};
int G11Ls::pal_save_light_tables(const char *name)
{
    if (name) {
        void *fp = f539610(name, "wb");
        if (fp) {
            int r = f539660(field_2a4, 0x20000, 1, fp);
            f5394d0(fp);
            if (r == 1)
                return r;
            OutputDebugStringA("Failed to save light tables\r\n");
        }
    }
    return 0;
}
