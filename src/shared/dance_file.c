/* dance_file.c: reads the dance of one character in one outfit.
 * In:     a .dance file; form.h says how it is laid out
 * Out:    what moves her, frame by frame
 * Test:   tests/5_play/test_dance.c */
#include "dance_file.h"
#include "character_inside.h"

static const char WHAT[] = "the dance";

static bool read_dance(const struct character *her, const struct dance *in_default, struct clip *clip, struct reader *r)
{
    const struct file_dance *head = take(r, 1, sizeof *head, WHAT);
    if (!head) return false;
    if (head->made_for != checksum_in_head(her->file))
        return refuse(r->why, "it was made for another version of her %s file.", her->defaults ? "outfit's" : "character's");
    *clip = (struct clip){ .frames = head->frames, .rate = head->rate, .length = head->length, .leaves_outfit = head->leaves_outfit != 0 };
    if (!clip_read_tracks(clip, head->tracks, her->bone_count, her->shape_count, WHAT, r)) return false;
    return !in_default || outfit_join_clip(her, clip, &in_default->clip, WHAT, r->why);
}

bool dance_file_open(const wchar_t *path, const struct character *her, const struct dance *in_default, struct dance *dance, char why[REASON_ROOM])
{
    struct reader r = { .why = why };
    *dance = (struct dance){ .file = file_open(path, &DANCE_FILE, &r) };
    if (dance->file && read_dance(her, in_default, &dance->clip, &r)) return true;
    dance_file_close(dance);
    return false;
}

bool dance_file_borrow(const struct character *her, const struct dance *in_default, struct dance *dance, char why[REASON_ROOM])
{
    const struct clip *all = &in_default->clip;
    *dance = (struct dance){ .clip = { .frames = all->frames, .rate = all->rate, .length = all->length, .leaves_outfit = true } };    /* what only this outfit has, nothing moves */
    if (outfit_join_clip(her, &dance->clip, all, WHAT, why)) return true;
    dance_file_close(dance);
    return false;
}

void dance_file_close(struct dance *dance)
{
    clip_free(&dance->clip);
    file_close(dance->file);
    dance->file = NULL;
}
