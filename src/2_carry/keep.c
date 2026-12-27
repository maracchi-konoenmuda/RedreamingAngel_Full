/* keep.c: writes what comes out: a dance with a section that goes otherwise, the movement as it is stored, and a dance's text that names them.
 * In:     a dance as it is, and how her bones go in some of its frames; a dance's text
 * Out:    files in a folder of their own. All that is not carried over is the same in them, bit by bit
 * Test:   tests/2_carry/test_carry.c */
#include "keep.h"
#include "memory.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const double SAME = 1e-5;                     /* m, or of a turn's numbers; what differs by no more than that is rounding */
enum { MOST_NUMBERS = 4 };

/* ---- A dance ---- */

/* How the bone goes in a frame that is laid in, as numbers of a key that goes on from the one that is there. */
static void key_of(const struct laid_in *in, int bone, uint32_t moves, int f, const float *there, float *key)
{
    double share = in->wanted[bone] == WANTED_WHOLLY ? 1 : in->share[f];
    if (moves == TRACK_POSITION) {
        struct vec p = mix_vecs((struct vec){ there[0], there[1], there[2] }, in->hers->places[bone][f], share);
        key[0] = (float)p.x, key[1] = (float)p.y, key[2] = (float)p.z;
    } else {
        struct quat was = { there[0], there[1], there[2], there[3] }, q = near_to(mix_quats(was, in->hers->turns[bone][f], share), was);
        key[0] = (float)q.x, key[1] = (float)q.y, key[2] = (float)q.z, key[3] = (float)q.w;
    }
}

/* A track as it is, or with the frames that are laid in. Of a bone that stood still there is one key; it stays so if it goes on standing still. */
static bool put_track(struct bytes *b, const struct track *track, int bone, const struct laid_in *in, int frames)
{
    struct file_track head = track->head;
    int each = (int)track_numbers(head.moves), wide = each * (int)sizeof(float);
    bool still = head.keys == 1, goes = bone >= 0 && in->wanted[bone] != NOT_WANTED && (head.moves == TRACK_POSITION ? in->hers->places[bone] != NULL : head.moves == TRACK_TURN && in->hers->turns[bone]);
    if (still && goes) {
        bool differs = false;
        for (int f = 0; f < in->hers->frames && !differs; f++) {
            float key[MOST_NUMBERS];
            key_of(in, bone, head.moves, f, track->keys, key);
            for (int k = 0; k < each; k++) differs = differs || fabs((double)key[k] - track->keys[k]) > SAME;
        }
        goes = differs;
    }
    if (still && goes) head.keys = (uint32_t)frames;
    bool right = bytes_put(b, &head, sizeof head);
    if (!goes) return right && bytes_put(b, track->keys, (size_t)head.keys * wide);
    for (int f = 0; right && f < frames; f++) {
        const float *there = track->keys + (still ? 0 : (size_t)f * each);
        float key[MOST_NUMBERS];
        int at = f - in->first;
        bool is_in = at >= 0 && at < in->hers->frames;
        if (is_in) key_of(in, bone, head.moves, at, there, key);
        right = bytes_put(b, is_in ? key : there, wide);
    }
    return right;
}

bool keep_dance(const wchar_t *path, const struct character *her, const struct dance *dance, const struct laid_in *in, char why[REASON_ROOM])
{
    struct bytes b;
    const struct clip *clip = &dance->clip;
    bool right = bytes_begin(&b) && bytes_put(&b, dance->file + sizeof(struct file_head), sizeof(struct file_dance));
    for (uint32_t i = clip->borrowed; right && i < clip->track_count; i++) {
        const struct file_track *head = &clip->tracks[i].head;
        int bone = head->moves == TRACK_POSITION || head->moves == TRACK_TURN ? (her->defaults ? her->bones_in_default[head->target] : (int)head->target) : -1;
        right = put_track(&b, &clip->tracks[i], bone, in, (int)clip->frames);
    }
    right = right ? bytes_keep(&b, path, &DANCE_FILE, why) : refuse(why, "there is no memory for it.");
    bytes_free(&b);
    return right;
}

/* ---- The dance's text ---- */

/* What a line's word now says, or false if the line stays as it is. dancer: of which of them the line is, or -1. */
static bool says_now(const char *word, const struct dance_text *text, int dancer, const wchar_t *folder, wchar_t says[2 * MAX_PATH])
{
    const char *name = dancer < 0 ? "" : text->dancers[dancer].name;
    if (!strcmp(word, "movement")) wcscpy_s(says, 2 * MAX_PATH, folder);
    else if (!strcmp(word, "dance")) swprintf_s(says, 2 * MAX_PATH, L"%s/%hs.dance", folder, name);
    else if (!strcmp(word, "outfit-dance")) swprintf_s(says, 2 * MAX_PATH, L"%s/%hs.Moonlit.dance", folder, name);
    else return false;
    return true;
}

bool keep_text(const wchar_t *path, const wchar_t *source, const struct dance_text *text, const wchar_t *folder, char why[REASON_ROOM])
{
    FILE *file = _wfopen(source, L"rb");
    struct bytes b = { 0 };
    char line[4096], word[TEXT_ROOM];
    int dancer = -1;
    bool right = file || refuse(why, "%ls cannot be read again.", source);
    while (right && fgets(line, sizeof line, file)) {
        wchar_t says[2 * MAX_PATH];
        char said[4 * FILE_ROOM];
        int before = 0, value = 0;
        if (sscanf(line, " %n%63s %n", &before, word, &value) < 1) word[0] = 0;
        if (!strcmp(word, "dancer")) dancer++;
        if (says_now(word, text, dancer, folder, says)) {
            if (wcslen(says) >= FILE_ROOM || !WideCharToMultiByte(CP_UTF8, 0, says, -1, said, sizeof said, NULL, NULL)) right = refuse(why, "the way from the data folder to %ls is too long for a dance's text; 127 letters are the most.", says);
            const char *ends = strchr(line, '\r') ? "\r\n" : "\n";
            right = right && ((bytes_put(&b, line, value) && bytes_put(&b, said, strlen(said)) && bytes_put(&b, ends, strlen(ends))) || refuse(why, "there is no memory for it."));
        } else right = bytes_put(&b, line, strlen(line)) || refuse(why, "there is no memory for it.");
    }
    if (file) fclose(file);
    right = right && bytes_keep_text(&b, path, why);
    bytes_free(&b);
    return right;
}
