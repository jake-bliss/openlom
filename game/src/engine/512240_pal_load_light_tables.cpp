#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/res_mgr.h"
extern ResMgr g_584ae8;
extern "C" int f5397f0(void *, int, int, void *);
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
struct __attribute__((aligned(8))) G11Lt : ViewCam {
    int pal_load_light_tables(lom_iptr id);
};
int G11Lt::pal_load_light_tables(lom_iptr id)
{
    if (id) {
        void *fp = g_584ae8.open_4fe6e0_2(id);
        if (fp) {
            int r = f5397f0(field_2a4, 0x20000, 1, fp);
            f5394d0(fp);
            if (r == 1)
                return r;
            OutputDebugStringA("Failed to load light tables\r\n");
        }
    }
    return 0;
}
