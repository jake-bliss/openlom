#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#ifdef __LP64__
extern "C" char *lom_sx_token_text(void *sx, unsigned a, long b, int c);
struct G9ErrSv { unsigned tag; union { int i; long p; } u; };
#define G9_ERRTOK lom_sx_token_text(this, ((G9ErrSv *)(b + 0xa58))->tag, ((G9ErrSv *)(b + 0xa58))->u.p, 0)
#else
#define G9_ERRTOK f4d1a80(*(unsigned *)(b + 0xa58), *(int *)(b + 0xa5c), 0)
#endif
void G9Sx::script_show_error()
{
    char buf[500];
    char *b = (char *)this;
    if (strlen(b + (3120)) == 0 && *(int *)(b + (3580)) == 0 && *(int *)(b + (3584)) == 0) {
        char *s = lom_sx_token_text(this, ((G9ErrSv *)(b + (3592)))->tag, ((G9ErrSv *)(b + (3592)))->u.p, 0);
        f53a090(buf, "%s : %s", s, b + (3380));
    } else {
        char *s = lom_sx_token_text(this, ((G9ErrSv *)(b + (3592)))->tag, ((G9ErrSv *)(b + (3592)))->u.p, 0);
        f53a090(buf, "%s(line %d, column %d) : %s : %s", b + (3120), *(int *)(b + (3580)), *(int *)(b + (3584)), s, b + (3380));
    }
    void *fp = f539610(b + (2300), "ab");
    if (fp) {
        f539580(fp, "%s\r\n", buf);
        f5394d0(fp);
    }
    if (*(int *)(b + (240)) != 0) {
        switch (((G9Rs *)&g_584ae8)->f5047e0(buf, "Script Error!", 2)) {
        case 3:
            script_dump_error_call_stack(b + (2300));
            g_5d1f74 = 0;
            *(int *)(b + (240)) = 0;
            *(int *)(b + (200)) = 1;
            *(int *)(b + (196)) = 1;
            PostQuitMessage(0);
            break;
        case 5:
            *(int *)(b + (240)) = 0;
            return;
        }
    }
}
