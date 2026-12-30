#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#ifdef __LP64__
struct G6Sw;
extern "C" int _ZN4G6Sw21imp_player_step_frameEv(G6Sw *s);
extern "C" int _Z19render_thunk_49d880v(G6Sw *s);
extern "C" int _Z19render_thunk_49d880v(G6Sw *s)
{
    return _ZN4G6Sw21imp_player_step_frameEv(s);
}
#else
void imp_player_step_frame(void);
void render_thunk_49d880(void)
{
    imp_player_step_frame();
}
#endif
