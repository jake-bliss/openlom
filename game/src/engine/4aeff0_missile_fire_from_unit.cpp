#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"

extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
#include "../../include/lom/direct.h"
extern char missile_msg_no_imp[];
extern int g_55cc24;
struct P1 {
    int *m(void *);
};
struct P2 {
    char *f(int) __asm__("__ZN7RecList11cls9_rec_atEi");
};
struct __attribute__((aligned(8))) Rec {
    char p[0x50];
    char lom_gap_0[76]; int f50; int  f54;
};
Rec *__fastcall f521e00(void *) __asm__("__ZN5G11Id20unit_type_get_recordEv");
extern P2 spell_missile_type_table;
extern GameState g_5aa12c;
extern Map g_5ae958;
#ifdef __LP64__
#include "../../include/lom/uslot.h"
struct Army4aeff0 {
    char p00[LOM_SZ(0x50, 160)];
    int f50;
    char p54[LOM_SZ(0x14, 36)];
    int f68;
};
#endif
struct Self : Entity {
    void missile_fire_from_unit(Entity *t);
};
void Self::missile_fire_from_unit(Entity *t)
{
    int s[23];
    unsigned flags;
#ifdef __LP64__
    Rec *r = f521e00(lom_urow(this, ((Army4aeff0 *)this)->f50));
#else
    Rec *r = f521e00((char *)this + PF(this, int, 0x50) * 0x4c + 0xc4);
#endif
    if (r == 0) {
        OutputDebugStringA(missile_msg_no_imp);
        return;
    }
    s[3] = ( lom_cld ( 8 , & id ));
#ifdef __LP64__
    s[5] = *lom_uword(lom_urow(this, 0), 0x20);
    int v = ((Army4aeff0 *)this)->f68;
#else
    s[5] = PF(this, int, 0xe4);
    int v = PF(this, int, 0x68);
#endif
    s[6] = ( lom_cld ( 8 , & t->id ));
    s[4] = 0;
    s[7] = 0;
    s[8] = r->f50;
    s[9] = r->f54;
    s[10] = g_55cc24;
    s[11] = (v != 0x12) - 1 & 2;
    v = -1;
    s[0] = ( lom_cld ( 8 , & location ));
    s[1] = 0;
    s[2] = v;
    s[17] = 0;
    s[18] = v;
    char *q = spell_missile_type_table.f(s[8]);
    if (q != 0)
        s[19] = PF(q, int, 48);
    else
        s[19] = v;
    s[13] = v;
    s[12] = 0;
    s[14] = 4;
    s[15] = 1;
    s[16] = v;
    int *p = g_5aa12c.missile_create_on_map(s);
    ((Entity *)p)->cls9_tu_4aec10();
    g_5ae958.get_flagword(&flags, location);
    if ((flags & 0x200000) != 0)
        p[(45)] = p[(45)] | 0x100000;
}
