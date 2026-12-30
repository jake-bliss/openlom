#include "../../include/lom/unit.h"
#include "../../include/lom/game/video/events_video.h"
#ifdef __LP64__
#define D2_NAME(pv, n) (*(char **)&(pv).i = (n))
#else
#define D2_NAME(pv, n) ((pv).i = (int)(n))
#endif
struct D2Fd {
    int attrib;
    int t1;
    int t2;
    int t3;
    int size;
    char name[260];
};
extern char *__cdecl f53b850(char *buf, int n);
extern int __cdecl f53b7b0(char *dir);
extern int __cdecl f53af20(char *pat, D2Fd *fd);
extern int __cdecl f53b050(int h, D2Fd *fd);
extern int __cdecl f53aa30(char *a, char *b, int n);
extern char script_dot_dir_name[];
extern char script_dotdot_dir_name[];
struct __attribute__((aligned(8))) D2Fe {
    int f00;
    void enum_dir(char *dir, char *pat, unsigned tag, int *ptr, D2Vm *vm);
};
void D2Fe::enum_dir(char *dir, char *pat, unsigned tag, int *ptr, D2Vm *vm)
{
    char cwd[0xb4];
    D2Fd fd;
    int h;
    int t;
    D2Sv pv;
    f53b850(cwd, 0xb4);
    if (f53b7b0(dir) != 0)
        return;
    lom_cst(8, &(f00),  (0));
    h = f53af20(pat, &fd);
    if (h != -1) {
        if (f53aa30(fd.name, script_dot_dir_name, 1) != 0 && f53aa30(fd.name, script_dotdot_dir_name, 2) != 0) {
            pv.tag = 8;
            D2_NAME(pv, fd.name);
            if (vm->sp != 0) {
                D2Sv *st = vm->stack;
                int n = vm->sp - 1;
                vm->sp = n;
                st[n] = pv;
            } else {
                vm->err = 3;
                vm->f4d4550();
                vm->err = 0;
                vm->aux = 0;
            }
            vm->f4d05e0(tag, ptr);
            t = vm->exit_flag;
            vm->exit_flag = vm->quit_flag;
            if (t != 0)
                return;
        }
        while (f53b050(h, &fd) == 0) {
            if (f53aa30(fd.name, script_dot_dir_name, 1) != 0 && f53aa30(fd.name, script_dotdot_dir_name, 2) != 0) {
                pv.tag = 8;
                D2_NAME(pv, fd.name);
                if (vm->sp != 0) {
                    D2Sv *st = vm->stack;
                    int n = vm->sp - 1;
                    vm->sp = n;
                    st[n] = pv;
                } else {
                    vm->err = 3;
                    vm->f4d4550();
                    vm->err = 0;
                    vm->aux = 0;
                }
                vm->f4d05e0(tag, ptr);
                t = vm->exit_flag;
                vm->exit_flag = vm->quit_flag;
                if (t != 0)
                    return;
            }
        }
    }
    f53b7b0(cwd);
}
