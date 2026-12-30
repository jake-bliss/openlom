#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b1.h"
void __cdecl op_createvirtualarmy(GameScript *vm)
{
    ScriptValue v;
    W4B1_POPR(vm, v);
    int id, fx;
    float f;
    if (!script_value_decode(&v, &id, &fx, &f)) {
        vm->error_code = 0xe;
        goto rep;
    }
    {
        W4b1_Saver *e = (W4b1_Saver *)((B482ac0 *)g_5aa12c)->f482ac0(id, 0);
        if (e == 0)
            return;
        void *fp = w4b1_fopen(((B505110 *)&g_dialog_reg)->f505110(6, -1), str_mode_wb);
        if (fp == 0)
            return;
        e->save(fp);
        w4b1_fclose(fp);
        fp = w4b1_fopen(((B505110 *)&g_dialog_reg)->f505110(6, -1), str_fopen_rb);
        if (fp == 0)
            return;
        *(int *)g_5aa12c = save_version;
        *(W4b1_Army **)g_5869f4 = new W4b1_Army;
        (*(W4b1_Army **)g_5869f4)->load(fp);
        w4b1_fclose(fp);
        W4B1_PUSH_RET(vm, lom_cld ( 8 , & ( *(int *)(*(char **)g_5869f4 + ( 80 ) ) )), full);
    }
full:
    vm->error_code = 3;
rep:
    vm->report();
    vm->error_code = 0;
    vm->error_aux = 0;
}
