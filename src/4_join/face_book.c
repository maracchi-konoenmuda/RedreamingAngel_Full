/* face_book.c: the faces that a dancer has: those of the clips that the game made for her, and those that the text puts together of them.
 * In:     a character; where the text says so, her file of the earlier project; the names of clips, by how they end
 * Out:    how much there is of each shape of her face, in each frame of a clip, or in the one face that a clip stands for
 * Test:   tests/4_join/test_faces.c */
#include "face_book.h"
#include "bone_name.h"
#include "earlier_form.h"
#include "character_inside.h"
#include "memory.h"
#include "result.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* What the game calls the shapes of a face, of all its characters. */
static const char MOUTH[] = "Fac_Mth", BROWS[] = "Fac_Ebr", EYES[] = "Fac_Eye", LEFT_EYE[] = "Fac_Eye_L", LOWER_LID[] = "Lowlid", ANGRY[] = "Angry";
static const char *const LIDS[] = { EYES_CLOSE, LEFT_WINKS, "Fac_Eye_R_Wink" }, *const WIDEST[] = { LEFT_CORNER_UP, LEFT_CORNER_OUT };

static bool begins_so(const char *name, const char *with) { return !strncmp(name, with, strlen(with)); }

int face_shape(const struct face_book *b, const char *name)
{
    for (int i = 0; i < b->shapes; i++) if (!strcmp(b->her->shapes[i].head->name, name)) return i;
    return -1;
}

void face_book_begin(struct face_book *b, const struct character *her, int dancer, const wchar_t *data, const struct faces_text *text)
{
    int n = (int)her->shape_count;
    *b = (struct face_book){ .her = her, .shapes = n, .dancer = dancer, .data = data, .text = text };
    bool **const LISTS[] = { &b->mouth, &b->brows, &b->eyes, &b->left_eye, &b->lids, &b->angry };
    for (int i = 0; i < _countof(LISTS); i++) *LISTS[i] = room_for(n, sizeof(bool));
    for (int i = 0; i < n; i++) {
        const char *name = her->shapes[i].head->name;
        b->mouth[i] = begins_so(name, MOUTH);
        b->brows[i] = begins_so(name, BROWS);
        b->eyes[i] = begins_so(name, EYES);
        b->left_eye[i] = begins_so(name, LEFT_EYE) && !strstr(name, LOWER_LID);
        b->angry[i] = name_ends(name, ANGRY);
        for (int k = 0; k < _countof(LIDS); k++) b->lids[i] = b->lids[i] || !strcmp(name, LIDS[k]);
    }
}

void face_book_end(struct face_book *b)
{
    for (int i = 0; i < b->clip_count; i++) free(b->clips[i].keys);
    for (int i = 0; i < b->face_count; i++) free(b->faces[i].shapes);
    free(b->clips); free(b->faces); free(b->mouth); free(b->brows); free(b->eyes); free(b->left_eye); free(b->lids); free(b->angry);
    *b = (struct face_book){ 0 };
}

/* ---- Clips ---- */

static double *room_of_clip(const struct face_book *b, int frames) { return room_for((size_t)frames * max(b->shapes, 1), sizeof(double)); }
static void put_keys(double *keys, int shapes, int frames, int shape, const struct track *t)
{
    for (int f = 0; f < frames; f++) keys[(size_t)f * shapes + shape] = t->keys[t->head.keys == 1 ? 0 : f];
}

/* What went out of her file when it was made, such as clips of combat, is in the one of the earlier project alone. */
static bool take_earlier(struct face_book *b, const char *name, const wchar_t *file, struct face_clip *to, char *why)
{
    wchar_t path[PATH_ROOM];
    char because[REASON_ROOM] = "";
    struct reader r = { .why = because };
    swprintf_s(path, PATH_ROOM, L"%s/%s", b->data, file);
    struct character her = { .file = file_open(path, &EARLIER_FILE, &r) };
    bool right = her.file && (her.name = take(&r, 2, NAME_ROOM, "its name")) != NULL && take(&r, 1, sizeof(uint32_t), "its first numbers") && character_read_body(&her, &r);
    for (uint32_t i = 0; right && !to->keys && i < her.clip_count; i++) {
        const struct file_earlier_clip *head = take(&r, 1, sizeof *head, "a clip");
        right = head && ends(head->name, sizeof head->name);
        bool is_it = right && head->frames && name_ends(head->name, name);
        if (is_it) { to->frames = (int)head->frames; to->keys = room_of_clip(b, to->frames); }
        for (uint32_t k = 0; right && k < head->tracks; k++) {
            struct track t;
            right = track_take(&t, "a clip", &r);
            if (!right || !is_it || t.head.moves != TRACK_SHAPE || t.head.target >= her.shape_count || (t.head.keys != 1 && t.head.keys != head->frames)) continue;
            int shape = face_shape(b, her.shapes[t.head.target].head->name);
            if (shape >= 0) put_keys(to->keys, b->shapes, to->frames, shape, &t);
        }
    }
    character_close(&her);
    if (!right) return refuse(why, "%ls: %s", path, because[0] ? because : "a clip has no proper name.");
    return to->keys || refuse(why, "%ls: there is no clip whose name ends in \"%s\".", path, name);
}

struct face_clip face_book_clip(struct face_book *b, const char *name, char why[REASON_ROOM])
{
    struct face_clip c = { 0 };
    for (int i = 0; i < b->clip_count; i++) if (!strcmp(b->clips[i].name, name)) return b->clips[i];
    strcpy_s(c.name, sizeof c.name, name);
    for (int i = 0; i < b->text->clip_count; i++) {
        const struct clip_text *elsewhere = &b->text->clips[i];
        if (elsewhere->dancer == b->dancer && !strcmp(elsewhere->clip, name) && !take_earlier(b, name, elsewhere->file, &c, why)) return (struct face_clip){ 0 };
    }
    for (uint32_t i = 0; !c.keys && i < b->her->clip_count; i++) {
        const struct clip *clip = &b->her->clips[i];
        if (!clip->frames || !name_ends(clip->head->name, name)) continue;
        c.frames = (int)clip->frames;
        c.keys = room_of_clip(b, c.frames);
        for (uint32_t k = 0; k < clip->track_count; k++) if (clip->tracks[k].head.moves == TRACK_SHAPE) put_keys(c.keys, b->shapes, c.frames, (int)clip->tracks[k].head.target, &clip->tracks[k]);
    }
    if (!c.keys) { refuse(why, "%s has no clip whose name ends in \"%s\".", b->her->name, name); return c; }
    b->clips = more_room(b->clips, b->clip_count, sizeof *b->clips);
    b->clips[b->clip_count] = c;
    b->clip_count++;
    return c;
}

/* ---- Faces ---- */

static const double *widest(struct face_book *b, const char *name, char *why)
{
    struct face_clip c = face_book_clip(b, name, why);
    int up = face_shape(b, WIDEST[0]), out = face_shape(b, WIDEST[1]), best = 0;
    if (!c.keys) return NULL;
    for (int f = 1; up >= 0 && out >= 0 && f < c.frames; f++) {
        const double *now = c.keys + (size_t)f * b->shapes, *was = c.keys + (size_t)best * b->shapes;
        if (now[up] + now[out] > was[up] + was[out]) best = f;
    }
    return c.keys + (size_t)best * b->shapes;
}

static bool take_some(struct face_book *b, const char *from, const bool *those, double *to, char *why)
{
    const double *there = from[0] ? widest(b, from, why) : to;
    if (!there) return false;
    for (int i = 0; i < b->shapes; i++) if (those[i]) to[i] = there[i];
    return true;
}

const double *face_book_face(struct face_book *b, const char *name, char why[REASON_ROOM])
{
    for (int i = 0; i < b->face_count; i++) if (!strcmp(b->faces[i].name, name)) return b->faces[i].shapes;
    const struct made_text *made = NULL;
    for (int i = 0; i < b->text->made_count; i++) if (!strcmp(b->text->made[i].name, name)) made = &b->text->made[i];
    const double *from = widest(b, made ? made->whole : name, why);
    if (!from) return NULL;
    struct face_named face = { .shapes = room_for(b->shapes, sizeof(double)) };
    strcpy_s(face.name, sizeof face.name, name);
    memcpy(face.shapes, from, b->shapes * sizeof(double));
    if (made && (!take_some(b, made->mouth, b->mouth, face.shapes, why) || !take_some(b, made->brows, b->brows, face.shapes, why) || !take_some(b, made->eyes, b->eyes, face.shapes, why))) {
        free(face.shapes);
        return NULL;
    }
    for (int i = 0; made && made->never_angry && i < b->shapes; i++) if (b->brows[i]) face.shapes[i] = b->angry[i] ? 0 : max(face.shapes[i], 0);
    for (int i = 0; made && i < made->shape_count; i++) {
        const int shape = face_shape(b, made->shapes[i].name);
        if (shape < 0) { refuse(why, "%s has no shape of the face that is called \"%s\", as the face \"%s\" asks for.", b->her->name, made->shapes[i].name, name); free(face.shapes); return NULL; }
        face.shapes[shape] = made->shapes[i].much;
    }
    b->faces = more_room(b->faces, b->face_count, sizeof *b->faces);
    b->faces[b->face_count] = face;
    return b->faces[b->face_count++].shapes;
}
