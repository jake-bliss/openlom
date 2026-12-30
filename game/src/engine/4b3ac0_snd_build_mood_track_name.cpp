#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
extern char snd_fmt_stinger_lose[];
extern char snd_fmt_stinger_win[];
extern char snd_fmt_mood_lose_b[];
extern char snd_fmt_mood_lose_a[];
extern char snd_fmt_mood_win_b[];
extern char snd_fmt_mood_win_a[];
extern char snd_fmt_mood_neutral_b[];
extern char snd_fmt_mood_neutral_a[];
extern "C" __declspec(dllimport) void *__stdcall GetDC(void *);
extern "C" __declspec(dllimport) int __stdcall TextOutA(void *, int, int, const char *, int);
extern void *g_584d54;
void G7Pq::snd_build_mood_track_name()
{
    G7Music *m = (G7Music *)this;
    switch (m->mood) {
    default:
        if (m->part == 0) {
            f53a090(m->next, snd_fmt_mood_neutral_a, m->path, m->variant);
        } else {
            f53a090(m->next, snd_fmt_mood_neutral_b, m->path, m->variant);
            m->variant = m->variant == 1 ? 2 : 1;
            goto done;
        }
        break;
    case 1:
        if (m->part == 0) {
            if (m->level == 5) {
                f53a090(m->next, snd_fmt_stinger_win, m->path);
                goto done;
            }
            f53a090(m->next, snd_fmt_mood_win_a, m->path, m->level);
        } else {
            if (m->level == 5) {
                m->stream[0].state = 1;
                goto done;
            }
            f53a090(m->next, snd_fmt_mood_win_b, m->path, m->level);
        }
        break;
    case 0:
        if (m->part == 0) {
            if (m->level == 5) {
                f53a090(m->next, snd_fmt_stinger_lose, m->path);
                goto done;
            }
            f53a090(m->next, snd_fmt_mood_lose_a, m->path, m->level);
        } else {
            if (m->level == 5) {
                m->stream[0].state = 1;
                goto done;
            }
            f53a090(m->next, snd_fmt_mood_lose_b, m->path, m->level);
        }
        break;
    }
done:
    if (m->show_name != 0) {
        void *dc = GetDC(g_584d54);
        TextOutA(dc, 10, 0x15e, m->next, strlen(m->next));
    }
}
