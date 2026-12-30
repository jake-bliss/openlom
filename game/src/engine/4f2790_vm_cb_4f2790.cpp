extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/file_windows.h"
#include "../../include/lom/lp64.h"
extern GameScript *game_script_vm;
struct E3Tab {
    int cnt;
    char *f4efe80(int i) __asm__("__ZN1T12cls4_get_recEi");
};
extern E3Tab spell_table;
struct __attribute__((aligned(8))) E3Blk {
    int w[15];
    int vm_cb_4f2790(int a, int b, int c);
char lom_gap_0[60]; };
extern E3Blk spell_cast_data;
#define PUSHV(V) \
    do { \
        GameScript *vm_ = game_script_vm; \
        if (vm_->sp != 0) { \
            ScriptValue *s_ = vm_->stack; \
            int n_ = vm_->sp - 1; \
            vm_->sp = n_; \
            s_[n_] = (V); \
        } else { \
            vm_->throw_error(3); \
        } \
    } while (0)
int E3Blk::vm_cb_4f2790(int a, int b, int c)
{
    char *rec = spell_table.f4efe80(w[0]);
    if (rec != 0 && (a >= 0 || b >= 0) && rec[(280)] != 0) {
        {
            ScriptValue ta;
            ta.tag = 1;
            ta.i = a;
            PUSHV(ta);
        }
        {
            ScriptValue tb;
            tb.tag = 1;
            tb.i = b;
            PUSHV(tb);
        }
        {
            ScriptValue tc;
            tc.tag = 1;
            tc.i = c;
            PUSHV(tc);
        }
        spell_cast_data = *this;
        game_script_vm->exec_checked(*(unsigned *)(rec + ( 280 )), LOM_SVSTORED(*(int *)(rec + ( 288 ))), -2);
        ScriptValue v = game_script_vm->pop_inline();
        switch (v.tag & 0xff) {
        case 1:
            return v.i;
        case 2:
            return v.i >> 8;
        case 4:
            return (int)v.f;
        }
        game_script_vm->throw_error(0xe);
    }
    return 0;
}
