#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct G10Ra { void f524230() __asm__("__Z28unit_type_table_release_impsP7G12Pool"); };
struct G10Rb { void f4af530() __asm__("__ZN7T4af53026missile_types_release_impsEv"); };
struct G10Rc2 { void mount_types_release_imps() __asm__("__ZN4G7Ar24mount_types_release_impsEv"); };
struct G10Rd { void f42e1b0() __asm__("__Z27aura_type_table_free_imagesP8G1DSpTab"); };
struct G10Re { void f43c2e0() __asm__("__ZN4Self30building_info_list_free_imagesEv"); };
struct G10Rf { void f4f1890() __asm__("__ZN8G10EvArr22imp_release_all_4f1890Ev"); };
struct G10Rg2 { void f50d110() __asm__("__ZN7T50d11014tsprite_50d110Ev"); };
extern G10Ra g_5cd2ec;
extern G10Rb spell_missile_type_table;
extern G10Rc2 g_5cd328;
extern G10Rd g_5cd334;
extern G10Re g_5cd310;
extern G10Rf spell_table;
extern G10Rg2 g_5cd304;
extern int sprite_zoom_mode;
struct G10Rh {
    void f4f76b0() __asm__("__ZN6Pool7614pool_tu_4f76b0Ev");
    int reset_4fd540(int n);
};
int G10Rh::reset_4fd540(int n)
{
    if (n >= 0 && n < 9) {
        sprite_zoom_mode = n;
        g_5cd2ec.f524230();
        spell_missile_type_table.f4af530();
        g_5cd328.mount_types_release_imps();
        g_5cd334.f42e1b0();
        g_5cd310.f43c2e0();
        spell_table.f4f1890();
        g_5cd304.f50d110();
        f4f76b0();
        return 1;
    }
    return 0;
}
