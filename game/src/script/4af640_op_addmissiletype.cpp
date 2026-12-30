#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h.h"
struct OhMis34 {
    ScriptValue v1;
    ScriptValue v2;
    ScriptValue v3;
    int fi;
    int ids[6];
    void f4af120() __asm__("__ZN5Slots15cls9_slots_initEv");
};
void __cdecl op_addmissiletype(GameScript *vm)
{
    OhMis34 m;
    m.f4af120();
    int fx;
    float fl;
    ScriptValue v = ((OhVM *)vm)->pop_raise_inline();
    if (!script_value_decode(&v, &m.fi, &fx, &fl)) {
        vm->throw_error(0xe);
        return;
    }
    ScriptValue a = ((OhVM *)vm)->pop_raise_inline();
    m.v3 = a;
    if ((a.tag & 0xff) != 0) {
        ScriptValue b = vm->pop_inline();
        m.v2 = b;
        if ((b.tag & 0xff) != 0) {
            ScriptValue c = vm->pop_inline();
            m.v1 = c;
            if ((c.tag & 0xff) != 0) {
                int r = ((OhMisTab *)&spell_missile_type_table)->f4af4d0(&m.v1);
                VM_PUSH_LOCALVAL(vm, 1, r);
                if (r < 0)
                    vm->set_error_message(g_55ccd4);
            }
        }
    }
}
