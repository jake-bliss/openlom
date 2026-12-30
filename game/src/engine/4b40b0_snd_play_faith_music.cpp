#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
extern char str_music_life_wav[];
extern char snd_path_music_water[];
extern char snd_path_music_air[];
extern char snd_path_music_chaos[];
extern char snd_path_music_order[];
extern char snd_path_music_death[];
extern char snd_path_music_fire[];
extern char snd_path_music_earth[];
void G7Mu::snd_play_faith_music(int pl)
{
    if (lom_cld(8, &(f13b4)) == 0)
        return;
    if (fb0 != 0) {
        f4b3680((char *)&str_music_life_wav);
        return;
    }
    music_pick_toggle = 1 - music_pick_toggle;
    G7Pp2 *p = (pl < 0 || pl >= 16) ? 0 : (G7Pp2 *)&g_state.players[pl];
    if (p == 0)
        return;
    switch (p->f15b0) {
    case 0:
    case 6:
        if (music_pick_toggle == 0) {
            snd_play_file_on_slot((char *)&snd_path_music_earth, 0);
            return;
        }
        snd_play_file_on_slot((char *)&str_music_life_wav, 0);
        return;
    case 1:
    case 4:
        if (music_pick_toggle == 0) {
            snd_play_file_on_slot((char *)&snd_path_music_fire, 0);
            return;
        }
        snd_play_file_on_slot((char *)&snd_path_music_death, 0);
        return;
    case 2:
    case 3:
        if (music_pick_toggle == 0) {
            snd_play_file_on_slot((char *)&snd_path_music_order, 0);
            return;
        }
        snd_play_file_on_slot((char *)&snd_path_music_chaos, 0);
        return;
    case 5:
    case 7:
        if (music_pick_toggle == 0) {
            snd_play_file_on_slot((char *)&snd_path_music_air, 0);
            return;
        }
        snd_play_file_on_slot((char *)&snd_path_music_water, 0);
    }
}
