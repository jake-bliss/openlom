#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c4.h"
#include "../../include/lom/lp64.h"
#define LT_DEC(field) \
    { \
        ScriptValue t = g->pop(); \
        if (!script_value_decode(&t, &(field), &fx, LOM_SLOTF_ADDR(vm))) { g->raise_error(0xe); return; } \
    }
#define LT_BYTE(field) \
    if (!g->pop_int(LOM_SLOT_ADDR(vm))) return; \
    (field) = LOM_SLOT_BYTE(vm);
void __cdecl op_lightning(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    LOM_SLOTF_DECL(vm)
    W4c4Lt L;
    int fx;
    GameScript *g = vm;
    LT_DEC(L.f24)
    LT_DEC(L.f54)
    LT_DEC(L.f50)
    LT_DEC(L.f44)
    L.f48 = g->pop();
    if (!*(char *)&L.f48) return;
    LT_BYTE(L.c43)
    LT_BYTE(L.c3f)
    LT_BYTE(L.c42)
    LT_BYTE(L.c3e)
    LT_BYTE(L.c41)
    LT_BYTE(L.c3d)
    LT_BYTE(L.c40)
    LT_BYTE(L.c3c)
    LT_DEC(L.f20)
    LT_DEC(L.f1c)
    LT_DEC(L.f34)
    LT_DEC(L.f30)
    LT_DEC(L.f38)
    LT_DEC(L.f18)
    if (!g->pop_int(&L.f10)) return;
    if (!g->pop_int(&L.fc)) return;
    if (!g->pop_int(&L.f14)) return;
    if (!g->pop_int(&L.f8)) return;
    if (!g->pop_int(&L.f4)) return;
    ((W4c4B4a2da0 *)((char *)&g_584ae8 + (640)))->lightning_add_bolt(&L);
}
