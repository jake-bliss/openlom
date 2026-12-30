#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
extern char str_music_life_wav[];
extern int g_583ae0[2];
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
#include "../../include/lom/direct.h"
#pragma intrinsic(memset)
void __stdcall snd_stream_pump_timer(int a, int b, int c, int d, int e)
{
    void *ptr1 = 0;
    G7Music *m = (G7Music *)&g_585408;
    if (m->in_pump == 0) {
        EnterCriticalSection(snd_stream_critsec);
        m->in_pump = 1;
        for (int idx = 0; idx < 2; idx++) {
            G7Sb *s = &m->stream[idx];
            unsigned play, wr, len, len1;
            unsigned lo, hi;
            int t;
            if (s->fp == 0 || s->s == 0)
                continue;
            s->s->vt->getpos(s->s, &play, &wr);
            if (s->state == 0) {
                hi = s->bytes;
                lo = 0;
            } else if (s->state == 2) {
                hi = s->half;
                if (play < hi)
                    continue;
                lo = 0;
                s->state = 3;
            } else if (s->state == 3) {
                lo = s->half;
                if (play >= lo)
                    continue;
                hi = s->bytes;
                s->state = 2;
            } else {
                if (s->state == 1) {
                    int v = g_583ae0[idx];
                    if (v == 2) {
                        if (play >= s->half)
                            goto reset;
                    } else if (v == 3) {
                        if (play < s->half)
                            goto reset;
                    }
                }
                continue;
            }
            len = hi - lo;
            if (s->s->vt->lock(s->s, lo, len, &ptr1, &len1, 0, 0, 0) != 0)
                continue;
            t = g7_53ac20(s->fp);
            if ((int)(t + hi - lo) >= (int)s->size) {
                memset(ptr1, 0, len);
                int n = s->size - t;
                eng_fread(ptr1, n, 1, s->fp);
                g_583ae0[idx] = s->state;
                if (s->mode == 0) {
                    if (s->stop != 1) {
                        ((G7Fp *)s)->f4b3c50();
                        if (s->fp != 0)
                            eng_fread((char *)ptr1 + n, s->half - n, 1, s->fp);
                    } else {
                        s->state = 1;
                    }
                } else if (s->mode == 3) {
                    if (s->stop != 1) {
                        eng_free(s->fp);
                        s->fp = ((G7Rm2 *)&g_584ae8)->f4fe6e0(str_music_life_wav);
                        snd_find_wav_data_chunk((char *)s);
                        if (s->fp != 0)
                            eng_fread((char *)ptr1 + n, s->half - n, 1, s->fp);
                    } else {
                        s->state = 1;
                    }
                } else if (s->mode == 2) {
                    s->state = 1;
                } else if (s->mode == 1) {
                    s->state = 1;
                }
            } else {
                if (eng_fread(ptr1, len, 1, s->fp) < 1) {
                    s->s->vt->unlock(s->s, ptr1, len1, 0, 0);
                    continue;
                }
            }
            s->s->vt->unlock(s->s, ptr1, len1, 0, 0);
            if (s->fp == 0)
                goto reset;
            if (s->state == 0) {
                s->s->vt->setvol(s->s, idx == 0 ? m->volume : m->speech_volume);
                s->s->vt->play(s->s, 0, 0, 1);
                s->state = 2;
                s->done = 0;
            }
            continue;
        reset:
            s->snd_stream_close();
            s->done = 1;
            s->stop = 0;
        }
        m->in_pump = 0;
        LeaveCriticalSection(snd_stream_critsec);
    }
}
