#pragma once
#include "engine_externs.h"

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
void __cdecl eng_qsort(void *base, int n, int size, int (__cdecl *cmp)(const void *, const void *));
int __cdecl entity_cmp_a(const void *a, const void *b);
int __cdecl entity_cmp_b(const void *a, const void *b);
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
void __fastcall script_trace_helper(GameScript *vm);
extern "C" int strncmp(const char *, const char *, unsigned);
extern "C" char *strncpy(char *, const char *, unsigned);
extern "C" void qsort(void *, __SIZE_TYPE__, __SIZE_TYPE__, int (__cdecl *)(const void *, const void *));
int __stdcall script_field_push(GameScript *vm, int offset, int type, void *base);
int __stdcall script_field_pop(GameScript *vm, int offset, int type, void *base);
int __cdecl fetch_unit(GameScript *vm, EngUnit **out);
int __cdecl fetch_unit2(GameScript *vm, EngUnit **out, int *idx);
int __cdecl fetch_kind7(GameScript *vm, EngKind7 **out);
int __cdecl fetch_kind3(GameScript *vm, EngKind3 **out);
int __cdecl fetch_dialog(GameScript *vm, EngDialog **out);
int __cdecl fetch_498040(GameScript *vm, EngObj498040 **out);
int __cdecl fetch_player(GameScript *vm, EngPlayer **out);
int __cdecl fetch_sprite(GameScript *vm, EngSprite **out);
int __fastcall script_set_path_660(GameScript *vm, int edx_unused, const char *s);
int __fastcall script_set_path_55c(GameScript *vm, int edx_unused, const char *s);
int __fastcall script_set_path_764(GameScript *vm, int edx_unused, const char *s);
void __fastcall script_set_field_88(GameScript *vm, int edx_unused, int v);
int __cdecl c3_fwrite(const void *p, int size, int n, void *fp);
int __cdecl c3_fread(void *p, int size, int n, void *fp);
int __fastcall script_name_to_buf(GameScript *vm, int edx_unused, unsigned tag, int payload, void *fp);
int __fastcall script_name_from_buf(GameScript *vm, int edx_unused, ScriptValue *out, void *fp);
char * __fastcall c3_val_text(GameScript *vm, int edx_unused, unsigned tag, lom_svpay payload, int z);
extern "C" double sqrt(double);
Entity *__cdecl f47cbd0();
extern "C" __declspec(dllimport) void __stdcall h54d0f8(const char *);
int __cdecl h53a110(void);
int __cdecl unit_get_build_cost(int a, int b, EntId *e, Out5 *o);
