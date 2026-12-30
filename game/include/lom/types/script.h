#pragma once

#ifndef LOM_GS_REPORT_SYM
#define LOM_GS_REPORT_SYM
#endif
#ifndef LOM_GS_PUSH_VALUE_SYM
#define LOM_GS_PUSH_VALUE_SYM
#endif
#ifndef LOM_GS_SET_ERROR_SYM
#define LOM_GS_SET_ERROR_SYM __asm__("__ZN4G9Sx26script_raise_error_messageEPc")
#endif
#ifndef LOM_GS_RUN_STRING_SYM
#define LOM_GS_RUN_STRING_SYM
#endif
#ifndef LOM_GS_EXEC_VALUE_SYM
#define LOM_GS_EXEC_VALUE_SYM __asm__("__ZN10GameScript13exec_value_svE11ScriptValue")
#endif
#ifndef LOM_GS_THROW_VIEW
#define LOM_GS_THROW_VIEW
#endif
#ifndef LOM_GS_POP_VIEW
#define LOM_GS_POP_VIEW
#endif
#ifndef LOM_GS_POP_OUT
#define LOM_GS_POP_OUT
#endif

struct ScriptDict;
struct ScriptDictEntry;
struct ScriptArray;
struct NameRec;
struct AllocNode;

struct GameScript {
    lom_iptr files[20];
    ScriptValue *stack;
    int sp;
    int stack_limit;
    ScriptDict **dict_stack;
    int dict_top;
    int dict_capacity;
    int unk_68;
    int exit_flag;
    int quit_flag;
    NameRec *name_root;
    int name_next;
    int name_capacity;
    struct NameRec **names;
    struct AllocNode *alloc_list;
    int f88;
    int percent_comment;
    int error_code;
    ScriptValue cur_token;
    ScriptValue undef_name;
    int error_aux;
    ScriptValue trace[100];
    int trace_aux[100];
    int trace_index;
    char path_55c[0x104];
    char path_660[0x104];
    char path_764[0x104];
    void *file_868;
    int f86c; lom_iptr f870; lom_iptr f874; int f878; int  f87c;
    char error_source_file[0x104];
    char error_description[0xc8];
    int error_line;
    int error_column;
    int unk_a54;
    ScriptValue error_operator;
    int unk_a60;
    lom_iptr unk_a64;
    int tab_width;
    int fa6c; lom_iptr fa70; lom_iptr fa74; int cnt;
    int string_bytes;
    int dict_bytes;
    int array_bytes;
    int fa88; int fa8c;
    int name_bytes;
    int fa94; int fa98;
    int alloc_bytes;
    char unk_aa0[4];

    void report() LOM_GS_REPORT_SYM;
    void raise_error(int code);
    void throw_error(int code)
    { LOM_GS_THROW_VIEW
        error_code = code;
        report();
        error_code = 0;
        error_aux = 0;
    }
    ScriptValue pop();
    LOM_GS_POP_OUT
    ScriptValue pop_inline()
    { LOM_GS_POP_VIEW
        ScriptValue v;
        if (sp < stack_limit) {
            ScriptValue *s = stack;
            int n = sp + 1;
            sp = n;
            v = s[n - 1];
            return v;
        }
        throw_error(6);
        v.tag = 0;
        return v;
    }
    void push(unsigned tag, lom_svpay payload);
    void push_value(ScriptValue v) LOM_GS_PUSH_VALUE_SYM;
    int pop_int(int *out);
    void set_error_message(const char *s) LOM_GS_SET_ERROR_SYM;

    void *alloc(int bytes);
    int free_block(void *block);
    int release_value(unsigned tag, lom_svpay payload);
    int len_ctl1(const char *s);
    int tag_eq(int a, int b);
    void run_string(char *s) LOM_GS_RUN_STRING_SYM;
    char *tag_text(unsigned tag, lom_svpay payload);
    void push_true();
    void print_helper(lom_svpay arg);
    void exec_native(unsigned tag, lom_svpay payload);
    void exec_array_end(unsigned tag, lom_svpay payload);
    void exec_proc_end(unsigned tag, lom_svpay payload);
    void exec_dict_end(unsigned tag, lom_svpay payload);
    void exec_value(unsigned tag, lom_svpay payload) LOM_GS_EXEC_VALUE_SYM;
    void exec_value_sv(ScriptValue v);
    void exec_value_pair(unsigned tag, int *payload) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
    void exec_checked_ptr(unsigned tag, int *payload, int net_pop) __asm__("__ZN10GameScript12exec_checkedEj9lom_svpayi");
    void exec_checked_int(int tag, int payload, int net_pop) __asm__("__ZN10GameScript12exec_checkedEj9lom_svpayi");
    void exec_checked(unsigned tag, lom_svpay payload, int net_pop);
    ScriptDictEntry *dict_find(ScriptDict *d, unsigned tag, lom_iptr key);
    ScriptDictEntry *dict_find_stack(unsigned tag, int key);
    void replace_array(ScriptArray *a, const ScriptValue *old, const ScriptValue *nw);
    int bind_array(unsigned tag, ScriptArray *a);


    void impl_clear();
    void impl_count();
    void impl_protectdict();
    void impl_unprotectdict();
    void impl_undef();
    void impl_debug();
    void impl_and();
    void impl_not();
    void impl_or();
    void impl_xor();
    void impl_cvlit();
    void impl_cvx();
    void impl_xcheck();
    void impl_neg();
    void impl_abs();
    void impl_aload();
    void impl_astore();
    void impl_bitshift();
    void impl_sqrt();
    void impl_cos();
    void impl_sin();
    void impl_tan();
    void impl_atan();
    void impl_increment();
    void impl_decrement();
    void impl_dir();
    void impl_file();
    void impl_closefile();
    void impl_read();
    void impl_write();
    void impl_readline();
    void impl_type();
    void impl_cvi();
    void impl_cvn();
    void impl_cvr();
    void impl_cvf();
    void impl_cvs();
    void impl_length();
    void impl_copy();
    void impl_load();
    void impl_if();
    void impl_ifelse();
    void impl_loop();
    void impl_repeat();
    void impl_for();
    void impl_forall();
    void impl_sort();
    void impl_rand();
    void impl_array();
    void impl_dict();
    void impl_string();
    void impl_print();
    void impl_seterrorproc();
    void impl_geterrorproc();
    void script_report_current_error() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void script_raise_error_message(char *) __asm__("__ZN4G9Sx26script_raise_error_messageEPc");
    int exec_value_sv_2(int, lom_svpay) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
    void f4d4a10(unsigned *) __asm__("__ZN4G9Lx7f4d4a10EPj");
    void error_text(const char *) __asm__("__ZN4G9Sx26script_raise_error_messageEPc");
    void script_vm_dispatch_token(int, lom_iptr) __asm__("__ZN4D4Vm24script_vm_dispatch_tokenE11ScriptValue");
    int army_reset_41da00() __asm__("__ZN5ArmyR17army_reset_41da00Ev");
    void exec_value_pair(unsigned, lom_svpay) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
};
#ifdef __LP64__
static_assert(__builtin_offsetof(GameScript, f88) == 240, "");
static_assert(__builtin_offsetof(GameScript, percent_comment) == 244, "");
static_assert(__builtin_offsetof(GameScript, fa88) == 3664, "");
static_assert(__builtin_offsetof(GameScript, fa8c) == 3668, "");
static_assert(__builtin_offsetof(GameScript, name_bytes) == 3672, "");
static_assert(__builtin_offsetof(GameScript, fa94) == 3676, "");
static_assert(__builtin_offsetof(GameScript, fa98) == 3680, "");
static_assert(__builtin_offsetof(GameScript, alloc_bytes) == 3684, "");
#endif
