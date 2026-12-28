/* sole_lines.c: how far away a shoe is that stands, by the line of its sole in the picture: the lowest edge of the dancer's outline where the shoe is.
 * In:     the outlines of a reading; the reading as the camera saw it; how the camera moved
 * Out:    in each picture and of each foot, how far ahead of the camera the middle of the shoe is on the studio's floor
 * Test:   tests/2_carry/test_camera_moves.c */
#include "sole_lines.h"
#include "even.h"
#include "memory.h"
#include "reading_file.h"
#include <stdlib.h>
#include <string.h>

static const double HALF_WIDE = 0.045, HALF_LONG = 0.12;    /* m; a shoe's sole as seen from above, an oval: its near edge is what is seen, and its middle what is asked for. Measured by eye at 17 shoes */
static const double FLAT = 0.07;                   /* m; so much higher than the ball the ankle of a flat foot is at most; it is 0.05 as it stands. One that is on its toes shows no line of its sole */
static const double LEAST_WIDE = 8;                /* pixels of the video to each side: a shoe seen from its end has all its joints in one column */
static const double SEEN_SHARE = 0.4;              /* of a shoe's columns: with fewer than that it is hidden, and what is left may be its heel alone */
static const double FAR_FROM_READ = 0.5;           /* m; a line that says so much else than the reading is of something else */

/* ---- The outlines ---- */

/* An outline as runs of pixels: only the last row in which a column is inside is kept. */
static bool take_lowest(struct reader *from, short *rows)
{
    const uint32_t *count = take(from, 1, sizeof *count, "an outline"), *lengths = count ? take(from, *count, sizeof *lengths, "an outline") : NULL;
    size_t at = 0;
    if (!lengths) return false;
    for (int x = 0; x < MASK_WIDE; x++) rows[x] = -1;
    for (uint32_t i = 0; i < *count; at += lengths[i++]) {
        if (lengths[i] > MASK_PIXELS - at) return refuse(from->why, "one of its outlines is larger than a picture.");
        if (i & 1) for (size_t k = at; k < at + lengths[i]; k++) rows[k % MASK_WIDE] = (short)(k / MASK_WIDE);
    }
    return true;
}

bool lowest_edges_open(const wchar_t *path, struct lowest_edges *e, char why[REASON_ROOM])
{
    struct reader from = { .why = why };
    *e = (struct lowest_edges){ 0 };
    const uint8_t *file = file_open(path, &OUTLINES_FILE, &from);
    const struct file_outlines *head = file ? take(&from, 1, sizeof *head, "its beginning") : NULL;
    bool right = head && ((head->frames > 0 && head->dancers > 0 && head->dancers <= MOST_DANCERS && head->first >= 0) || refuse(why, "its numbers make no sense."));
    const void *names = right ? take(&from, head->dancers, NAME_ROOM, "the names") : NULL;
    if (names) {
        *e = (struct lowest_edges){ head->first, head->frames, head->dancers, room_for(head->dancers, NAME_ROOM), room_for((size_t)head->frames * head->dancers * MASK_WIDE, sizeof *e->rows) };
        memcpy(e->names, names, (size_t)head->dancers * NAME_ROOM);
        for (int i = 0; right && i < e->frames * e->dancers; i++) right = take_lowest(&from, e->rows + (size_t)i * MASK_WIDE);
    }
    file_close(file);
    if (!names || !right) { lowest_edges_free(e); return false; }
    return true;
}

void lowest_edges_free(struct lowest_edges *e)
{
    free(e->names);
    free(e->rows);
    *e = (struct lowest_edges){ 0 };
}

/* ---- One shoe in one picture ---- */

enum { ON_FOOT = 3 };    /* ankle, ball, tips */
struct shoe_seen { struct vec at[ON_FOOT]; double left, right, down; };    /* m in the studio; the columns that it goes over, and how far down its middle is: pixels of the video */

static struct shoe_seen shoe_seen(const struct seen *s, const int joints[ON_FOOT], const struct view *view, int p)
{
    struct shoe_seen shoe = { .left = INFINITY, .right = -INFINITY };
    for (int i = 0; i < ON_FOOT; i++) {
        size_t at = (size_t)p * s->joints + joints[i];
        double spot[2], those[WAYS_SEEN];
        for (int axis = 0; axis < 2; axis++) {
            int count = 0;
            for (int way = 0; way < WAYS_SEEN; way++) if (s->ways[way].points) those[count++] = s->ways[way].points[at][axis];
            spot[axis] = middle_of(those, count);
        }
        shoe.at[i] = view_place(view, vec_of(s->one.places[at]));
        shoe.left = fmin(shoe.left, spot[0]);
        shoe.right = fmax(shoe.right, spot[0]);
        if (i < 2) shoe.down += spot[1] / 2;
    }
    double lacks = LEAST_WIDE - (shoe.right - shoe.left) / 2;
    if (lacks > 0) { shoe.left -= lacks; shoe.right += lacks; }
    return shoe;
}

/* The edges of one picture; own: which of them is hers. A column counts if her other foot is not in front there, nor another dancer. */
static double line_says(const struct lowest_edges *e, const short *rows, int own, const struct shoe_seen *shoe, const struct shoe_seen *other, const struct view *view)
{
    double away[MASK_WIDE], x, half = (double)view->studio.size[0] / MASK_WIDE;
    int first = max((int)(shoe->left / half), 0), last = min((int)(shoe->right / half), MASK_WIDE - 1), count = 0;
    struct vec ahead = minus(shoe->at[1], shoe->at[0]);
    double along = hypot(ahead.x, ahead.z), aside = fabs(ahead.x) / fmax(along, 1e-6), away_from = fabs(ahead.z) / fmax(along, 1e-6);
    if (ahead.y < -FLAT || last < first) return NAN;
    for (int c = first; c <= last; c++) {
        double at = (c + 0.5) * half;
        int row = rows[own * MASK_WIDE + c];
        bool hidden = row < 0 || (at >= other->left && at <= other->right && other->down > shoe->down);
        for (int i = 0; i < e->dancers; i++) hidden = hidden || (i != own && rows[i * MASK_WIDE + c] > row);
        if (!hidden) view_floor(view, at, (row + 1) * half, 0, &x, &away[count++]);
    }
    if (count < SEEN_SHARE * (last - first + 1)) return NAN;
    double middle = middle_of(away, count) + 1 / hypot(aside / HALF_WIDE, away_from / HALF_LONG), read = (shoe->at[0].z + shoe->at[1].z) / 2;
    return fabs(middle - read) < FAR_FROM_READ ? middle : NAN;
}

bool sole_lines_find(const struct lowest_edges *e, const char *dancer, const struct seen *s, const struct studio *still, const struct camera_moves *moves, struct sole_lines *lines)
{
    static const char *const JOINTS[SIDES][ON_FOOT] = { { "LeftFoot", "LeftToeBase", "LeftToeEnd" }, { "RightFoot", "RightToeBase", "RightToeEnd" } };
    int joints[SIDES][ON_FOOT], own = 0, first = (int)floor(s->begins * FRAMES_A_SECOND + 0.5);
    bool there = true;
    *lines = (struct sole_lines){ s->pictures, { room_for(s->pictures, sizeof(double)), room_for(s->pictures, sizeof(double)) } };
    while (own < e->dancers && strncmp(e->names[own], dancer, NAME_ROOM)) own++;
    for (int side = 0; side < SIDES; side++) for (int i = 0; i < ON_FOOT; i++) there = (joints[side][i] = seen_joint(s, JOINTS[side][i])) >= 0 && there;
    for (int p = 0; p < s->pictures; p++) {
        int frame = first + p - e->first;
        for (int side = 0; side < SIDES; side++) lines->away[side][p] = NAN;
        if (!there || own == e->dancers || frame < 0 || frame >= e->frames || s->hidden[p]) continue;
        struct view view = camera_view(moves, still, first + p);
        struct shoe_seen shoes[SIDES];
        for (int side = 0; side < SIDES; side++) shoes[side] = shoe_seen(s, joints[side], &view, p);
        for (int side = 0; side < SIDES; side++) lines->away[side][p] = line_says(e, e->rows + (size_t)frame * e->dancers * MASK_WIDE, own, &shoes[side], &shoes[1 - side], &view);
    }
    return own < e->dancers;
}

void sole_lines_free(struct sole_lines *lines)
{
    for (int side = 0; side < SIDES; side++) free(lines->away[side]);
    *lines = (struct sole_lines){ 0 };
}
