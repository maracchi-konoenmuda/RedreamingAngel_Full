/* people.c: which of the people that SAM 3.1 found is which dancer.
 * In:     a file of the people, and where each dancer is at some moments
 * Out:    a file with an outline of each dancer in each frame; and who has no name
 * Test:   tests/1_read/test_read.c */
#include "people.h"
#include <stdlib.h>
#include <string.h>

enum { MOST_PEOPLE = 256 };                    /* that the model counts in one stretch; it found 4 to 6 */
enum { UNKNOWN = -2 };                         /* so far: neither a dancer nor NOBODY */
enum { SEEN_AS_STRANGER = 15 };                /* pictures, half a second: what is followed for less is a flicker */

struct seen { int32_t who, picture; struct runs runs; };
struct people { const uint8_t *file; uint32_t count; struct seen *seen; };

bool runs_take(struct reader *r, struct runs *runs)
{
    static uint8_t pixels[MASK_PIXELS];
    const uint32_t *count = take(r, 1, sizeof *count, "an outline");
    if (!count) return false;
    runs->count = *count;
    runs->lengths = take(r, *count, sizeof *runs->lengths, "an outline");
    return runs->lengths && (mask_take(*runs, pixels) || refuse(r->why, "an outline does not fill the picture."));
}

static bool open_people(const wchar_t *path, struct people *p, char *why)
{
    struct reader r = { .why = why };
    p->file = file_open(path, &PEOPLE_FILE, &r);
    const uint32_t *count = p->file ? take(&r, 1, sizeof *count, "its beginning") : NULL;
    if (!count) return false;
    if (*count > r.left / sizeof(int32_t)) return refuse(why, "it ends in the middle of an outline.");
    p->count = *count;
    p->seen = calloc((size_t)p->count + 1, sizeof *p->seen);
    if (!p->seen) return refuse(why, "there is no memory for it.");
    for (uint32_t i = 0; i < p->count; i++) {
        const int32_t *head = take(&r, 2, sizeof *head, "an outline");
        if (!head || !runs_take(&r, &p->seen[i].runs)) return false;
        p->seen[i].who = head[0];
        p->seen[i].picture = head[1];
        if (head[0] < 0 || head[0] >= MOST_PEOPLE || head[1] < 0) return refuse(why, "it counts somebody as %d in picture %d.", head[0], head[1]);
    }
    return true;
}

/* How many of the places on somebody lie in each outline of that moment. The one with the most of them is hers. */
static bool name_one(const struct people *p, const struct named *n, const struct dance_text *text, struct stretch s, int is[MOST_PEOPLE], char *why)
{
    static uint8_t pixels[MASK_PIXELS];
    const char *name = n->dancer == NOBODY ? "nobody" : text->dancers[n->dancer].name;
    double at = (double)(s.first + n->frame) / FRAMES_A_SECOND;
    int best = -1, most = 0, twice = 0;
    for (uint32_t i = 0; i < p->count; i++) {
        if (p->seen[i].picture != n->frame / FRAMES_FOR_ONE) continue;
        int hits = 0;
        mask_take(p->seen[i].runs, pixels);
        for (int k = 0; k < PLACES_ON_HER; k++) hits += pixels[(int)(n->at[k][1] / 2) * MASK_WIDE + (int)(n->at[k][0] / 2)];
        twice = hits > most ? 0 : twice || (hits && hits == most);
        if (hits > most) { most = hits; best = p->seen[i].who; }
    }
    if (best < 0) return refuse(why, "nobody was found where who-is-who.txt has %s at %.2f s.", name, at);
    if (twice) return refuse(why, "two people were found where who-is-who.txt has %s at %.2f s. Choose places on her that nobody else covers.", name, at);
    if (is[best] != UNKNOWN && is[best] != n->dancer)
        return refuse(why, "one and the same person is %s at %.2f s and %s at another moment: the model took one for the other, or a line of who-is-who.txt is wrong.",
                      name, at, is[best] == NOBODY ? "nobody" : text->dancers[is[best]].name);
    is[best] = n->dancer;
    return true;
}

static void middle_of(struct runs runs, float *x, float *y)
{
    static uint8_t pixels[MASK_PIXELS];
    double sum_x = 0, sum_y = 0, count = 0;
    mask_take(runs, pixels);
    for (int i = 0; i < MASK_PIXELS; i++) if (pixels[i]) { sum_x += i % MASK_WIDE; sum_y += i / MASK_WIDE; count++; }
    *x = count ? (float)(sum_x / count * 2) : 0;
    *y = count ? (float)(sum_y / count * 2) : 0;
}

static int find_strangers(const struct people *p, const int is[MOST_PEOPLE], struct stranger *strangers)
{
    int count = 0;
    for (int who = 0; who < MOST_PEOPLE && count < MOST_STRANGERS; who++) {
        if (is[who] != UNKNOWN) continue;
        int pictures = 0, first = 0, last = 0;
        const struct seen *there = NULL;
        for (uint32_t i = 0; i < p->count; i++) {
            const struct seen *s = &p->seen[i];
            if (s->who != who || !mask_area(s->runs)) continue;
            if (!there || s->picture < first) { first = s->picture; there = s; }
            if (s->picture > last) last = s->picture;
            pictures++;
        }
        if (pictures < SEEN_AS_STRANGER) continue;
        struct stranger *one = &strangers[count++];
        one->first = first * FRAMES_FOR_ONE;
        one->last = last * FRAMES_FOR_ONE + FRAMES_FOR_ONE - 1;
        middle_of(there->runs, &one->x, &one->y);
    }
    return count;
}

/* Somebody who was lost and found again is counted anew, so a dancer may have several outlines: they are put together. */
static bool put_outlines(const struct people *p, const int is[MOST_PEOPLE], const struct dance_text *text, struct stretch s, struct bytes *b)
{
    const struct file_outlines head = { s.first, s.frames, text->dancer_count };
    bool right = bytes_begin(b) && bytes_put(b, &head, sizeof head);
    for (int i = 0; right && i < text->dancer_count; i++) {
        char name[NAME_ROOM] = { 0 };
        strcpy_s(name, NAME_ROOM, text->dancers[i].name);
        right = bytes_put(b, name, sizeof name);
    }
    uint8_t *hers = malloc((size_t)MASK_PIXELS * MOST_DANCERS), *one = malloc(MASK_PIXELS);
    int pictures = (s.frames + FRAMES_FOR_ONE - 1) / FRAMES_FOR_ONE;
    for (int picture = 0; right && hers && one && picture < pictures; picture++) {
        memset(hers, 0, (size_t)MASK_PIXELS * MOST_DANCERS);
        for (uint32_t i = 0; i < p->count; i++) {
            int dancer = is[p->seen[i].who];
            if (p->seen[i].picture != picture || dancer < 0) continue;
            mask_take(p->seen[i].runs, one);
            for (int k = 0; k < MASK_PIXELS; k++) hers[(size_t)dancer * MASK_PIXELS + k] |= one[k];
        }
        for (int again = 0; again < FRAMES_FOR_ONE && picture * FRAMES_FOR_ONE + again < s.frames; again++)
            for (int i = 0; right && i < text->dancer_count; i++) right = mask_put(b, hers + (size_t)i * MASK_PIXELS);
    }
    right = right && hers && one;
    free(hers);
    free(one);
    return right;
}

bool people_name(const wchar_t *path, const struct dance_text *text, const struct who_is_who *who, struct stretch s, struct bytes *outlines,
                 struct stranger strangers[MOST_STRANGERS], int *stranger_count, char why[REASON_ROOM])
{
    struct people p = { 0 };
    int is[MOST_PEOPLE];
    for (int i = 0; i < MOST_PEOPLE; i++) is[i] = UNKNOWN;
    bool right = open_people(path, &p, why);
    for (int i = 0; right && i < who->count; i++) right = name_one(&p, &who->lines[i], text, s, is, why);
    if (right) {
        *stranger_count = find_strangers(&p, is, strangers);
        right = put_outlines(&p, is, text, s, outlines) || refuse(why, "there is no memory for the outlines.");
    }
    free(p.seen);
    file_close(p.file);
    return right;
}

bool outlines_open(const wchar_t *path, struct outlines *o, char why[REASON_ROOM])
{
    struct reader r = { .why = why };
    *o = (struct outlines){ .file = file_open(path, &OUTLINES_FILE, &r) };
    const struct file_outlines *head = o->file ? take(&r, 1, sizeof *head, "its beginning") : NULL;
    if (!head) { outlines_close(o); return false; }
    o->head = *head;
    bool right = (head->first >= 0 && head->frames > 0 && head->dancers > 0 && head->dancers <= MOST_DANCERS) || refuse(why, "its numbers make no sense.");
    right = right && (o->names = take(&r, head->dancers, sizeof *o->names, "the names")) != NULL;
    for (int i = 0; right && i < head->dancers; i++) right = ends(o->names[i], NAME_ROOM) || refuse(why, "a name in it has no end.");
    size_t count = right ? (size_t)head->frames * head->dancers : 0;
    if (right && count > r.left / sizeof(uint32_t)) right = refuse(why, "it ends in the middle of an outline.");
    if (right && !(o->of = calloc(count, sizeof *o->of))) right = refuse(why, "there is no memory for it.");
    for (size_t i = 0; right && i < count; i++) right = runs_take(&r, &o->of[i]);
    if (!right) outlines_close(o);
    return right;
}

struct runs outline_of(const struct outlines *o, int frame, int dancer) { return o->of[(size_t)frame * o->head.dancers + dancer]; }

void outlines_close(struct outlines *o)
{
    free(o->of);
    file_close(o->file);
    *o = (struct outlines){ 0 };
}
