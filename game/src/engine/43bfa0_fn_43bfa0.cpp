#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/script_push.h"
extern GameScript *game_script_vm;
#ifdef __LP64__
typedef unsigned long G43Rv;
typedef long G43Sv;
#else
typedef unsigned G43Rv;
typedef int G43Sv;
#endif
struct __attribute__((aligned(8))) Self {
    char p00[0x1c];
    char lom_gap_0[28]; unsigned tag;
    char lom_gap_1[4]; int payload;
    char lom_gap_2[4]; short s24;
    short s26;
    char p28[4];
    int v2c;
    G43Rv go(int a);
};
G43Rv Self::go(int a)
{
    unsigned pop_tag;
    G43Sv pop_val;
    if (tag == 0)
        return 0;
    pop_val = lom_cld(8, &(payload));
    if ((tag & 0xff) == 6 && (tag & 0x100) == 0) {
        LOM_PUSH_FIELDS(game_script_vm, (1), a);
        LOM_PUSH_FIELDS(game_script_vm, (1), (int)s24);
        LOM_PUSH_FIELDS(game_script_vm, (1), (int)s26);
        LOM_PUSH_FIELDS(game_script_vm, (1), v2c);
    }
    game_script_vm->exec_value(tag, LOM_SVSTORED(payload));
    GameScript *vm = game_script_vm;
    LOM_POP_RAW(vm, pop_tag, pop_val);
    if ((pop_tag & 0xff) == 0)
        return 0;
    return pop_val & ((pop_tag & 0xff) != 8) - 1;
}
