/* words.c: the words that a mouth forms in a movement as it is stored, .motion.
 * In:     the file, and which shapes of the face have the vowels
 * Out:    how far each is formed, from 0 to 1, frame by frame
 * Test:   tests/4_join/test_faces.c */
#include "words.h"
#include "form.h"
#include "memory.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { OF_BONE = 7, MOST = 1 << 20 };                        /* floats of a bone in a frame, which src/2_carry/movement.h explains; and more frames, bones or shapes no such file has */

bool words_open(const wchar_t *path, const struct faces_text *text, struct words *w, char why[REASON_ROOM])
{
    struct { char mark[8]; uint32_t frames; float rate; uint32_t bones, shapes; } head;
    char name[NAME_ROOM];
    FILE *file = _wfopen(path, L"rb");
    *w = (struct words){ 0 };
    if (!file) return refuse(why, "%ls cannot be opened.", path);
    bool right = fread(&head, sizeof head, 1, file) == 1 && !memcmp(head.mark, "MOTION01", 8) && head.frames < MOST && head.bones < MOST && head.shapes < MOST;
    if (right) {
        w->frames = (int)head.frames;
        right = !_fseeki64(file, (long long)head.bones * (NAME_ROOM + (long long)head.frames * OF_BONE * sizeof(float)), SEEK_CUR);
    }
    for (uint32_t i = 0; right && i < head.shapes; i++) {
        float *keys = room_for(head.frames, sizeof *keys);
        right = fread(name, sizeof name, 1, file) == 1 && fread(keys, sizeof *keys, head.frames, file) == head.frames;
        for (int k = 0; right && k < text->vowel_count; k++) if (!w->vowels[k] && !strncmp(name, text->vowels[k], sizeof name)) { w->vowels[k] = keys; keys = NULL; }
        free(keys);
    }
    fclose(file);
    if (!right) { words_close(w); return refuse(why, "%ls is no movement, or not whole.", path); }
    for (uint32_t f = 0; f < head.frames; f++) for (int k = 0; k < text->vowel_count; k++) if (w->vowels[k]) w->vowels[k][f] = min(max(w->vowels[k][f], 0), 1);
    return true;
}

void words_close(struct words *w)
{
    for (int k = 0; k < MOST_VOWELS; k++) free(w->vowels[k]);
    *w = (struct words){ 0 };
}
