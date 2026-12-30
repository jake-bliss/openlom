#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
extern "C" int feof(void *);
struct G7Hd {
    int len;
    char tag[4];
};
void __fastcall snd_find_wav_data_chunk(char *t)
{
    G7Sb *s = (G7Sb *)t;
    G7Hd h;
    if (s->fp == 0)
        return;
    g7_53a140(s->fp, 12, 1);
    while (!feof(s->fp)) {
        if (eng_fread(h.tag, 4, 1, s->fp) < 1 || eng_fread(&h.len, 4, 1, s->fp) < 1)
            return;
        if (strncmp(h.tag, snd_wav_fmt_chunk_tag, 3) != 0 && strncmp(h.tag, snd_wav_data_chunk_tag, 4) == 0) {
            s->size = h.len;
            return;
        }
        g7_53a140(s->fp, h.len, 1);
    }
}
