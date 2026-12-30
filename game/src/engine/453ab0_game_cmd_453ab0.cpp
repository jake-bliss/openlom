#include "../../include/lom/unit.h"
struct G2dCmd {
#ifdef __LP64__
    char *f505110(int, int) __asm__("__ZN4E4Fn19save_temp_file_pathEii");
#else
    int f505110(int, int);
#endif
};
extern G2dCmd g_584ae8;
struct G2dGame {
#ifdef __LP64__
    char *game_cmd_453ab0();
#else
    int game_cmd_453ab0();
#endif
};
#ifdef __LP64__
char *G2dGame::game_cmd_453ab0()
#else
int G2dGame::game_cmd_453ab0()
#endif
{
    return g_584ae8.f505110(0, -1);
}
