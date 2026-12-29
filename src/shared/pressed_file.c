/* pressed_file.c: how a dancer's flesh gives way in a dance: written frame by frame into one file, and read again.
 * In:     for each frame how far the nodes of a cage go, and which drawn points go with them; or a .pressed file
 * Out:    that file; or from it, for any moment, how far each node goes. A file that is damaged, or was made for another version of her or another dance, is refused in plain words
 * Test:   tests/4_press/test_pressed_file.c
 *
 * A .pressed is little-endian: file_head with "SUN PRES"; file_pressed; where the nodes are as she was built, three floats each; the points (struct pressed_point), by part and vertex;
 * of the nodes that ever move which they are, 4 bytes each, those that move first before the others; file_pressed_frame of each frame in which something presses; and then for each of these frames
 * how far its nodes go, three numbers of 16 bits each, in steps of STEP. A frame has only the first so many of those nodes: the others have not moved up to then. */
#include "pressed_file.h"
#include "bytes.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

static const struct file_kind PRESSED_FILE = { "SUN PRES", 2, "a file of how flesh gives way" };
static const char WHAT[] = "how flesh gives way";

static const float STEP = 0.000005f;                         /* m; a two-hundredth of a millimetre: nobody sees it, and with it 16 bits reach 16 cm, further than flesh gives way */
enum { FEWEST = 2, MOST_A_SIDE = 256 };                      /* nodes each way: a cell needs two, and a cage has some 60 */
static const float FARTHEST = 10;                            /* m; nobody's chest is that far from her spine */
static const float FASTEST = 1000;                           /* frames a second */

struct file_pressed {
    uint32_t made_for;                                       /* the checksum of her file, the character's or the outfit's */
    struct danced danced;                                    /* and those of her dance's files */
    float rate;                                              /* frames a second */
    uint32_t frames;                                         /* of the dance */
    uint32_t trunk, wide, high, deep;                        /* the bone that all is seen from; nodes each way */
    uint32_t points, movers, pressed;                        /* pressed: frames in which something presses */
};
struct file_pressed_frame { uint32_t frame, movers; };
_Static_assert(sizeof(struct pressed_point) == 28, "lies in the file as it is");

struct pressed_file {
    const uint8_t *file;
    const struct file_pressed *head;
    const float (*built)[3];
    const struct pressed_point *points;
    const uint32_t *movers;
    const struct file_pressed_frame *frames;
    const int16_t (*steps)[3];
    size_t *first;                                           /* of each of these frames, where its steps begin */
};

bool pressed_name(const wchar_t *dance, const wchar_t *outfit, wchar_t *name, size_t room)
{
    static const wchar_t KIND[] = L".pressed", BETWEEN[] = L"/\\";
    const wchar_t *file = outfit ? outfit : dance;
    size_t folder = 0;
    if (outfit) {
        while (*(file + wcscspn(file, BETWEEN))) file += wcscspn(file, BETWEEN) + 1;
        for (size_t i = 0; dance[i]; i++) if (wcschr(BETWEEN, dance[i])) folder = i + 1;
    }
    if (folder + wcslen(file) + _countof(KIND) > room) return false;
    wmemcpy(name, dance, folder);
    name[folder] = 0;
    wcscat_s(name, room, file);
    wcscat_s(name, room, KIND);
    return true;
}

struct danced pressed_danced(const struct dance *dance, const struct dance *in_default)
{
    return (struct danced){ dance->file ? checksum_in_head(dance->file) : 0, in_default ? checksum_in_head(in_default->file) : 0 };
}

/* ---- What has to be right, in what is written and in what is read ---- */

static struct cage_size size_of(const struct file_pressed *h) { return (struct cage_size){ (int)h->wide, (int)h->high, (int)h->deep }; }
static bool side_is_right(uint32_t nodes) { return nodes >= FEWEST && nodes <= MOST_A_SIDE; }
static bool is_share(float share) { return share >= 0 && share <= 1; }    /* false for what is no number too */

static bool head_is_right(const struct file_pressed *h, const struct character *her, char *why)
{
    if (h->trunk >= her->bone_count) return refuse(why, "it goes by bone %u, which is not there.", h->trunk);
    if (!side_is_right(h->wide) || !side_is_right(h->high) || !side_is_right(h->deep)) return refuse(why, "its cage has %u by %u by %u nodes: from %d to %d each way can be used.", h->wide, h->high, h->deep, FEWEST, MOST_A_SIDE);
    if (!(h->rate > 0 && h->rate <= FASTEST)) return refuse(why, "it has no right number of frames a second.");
    return true;
}

static bool built_is_right(const float (*built)[3], int nodes, char *why)
{
    for (int n = 0; n < nodes; n++) for (int k = 0; k < 3; k++) if (!(fabsf(built[n][k]) < FARTHEST)) return refuse(why, "node %d of its cage lies nowhere near her.", n);
    return true;
}

/* In order, and none twice: whoever lays them on her does so on several cores. */
static bool points_are_right(const struct pressed_point *points, uint32_t count, struct cage_size size, const struct character *her, char *why)
{
    for (uint32_t i = 0; i < count; i++) {
        const struct pressed_point *p = &points[i], *before = i ? p - 1 : NULL;
        if (p->part >= her->part_count || p->vertex >= her->parts[p->part].head->vertices) return refuse(why, "point %u is one that she does not have.", i);
        if (before && (before->part > p->part || (before->part == p->part && before->vertex >= p->vertex))) return refuse(why, "point %u is out of order.", i);
        const uint32_t wide = (uint32_t)size.wide, high = (uint32_t)size.high, deep = (uint32_t)size.deep;
        if (p->cell % wide + 1 >= wide || p->cell / wide % high + 1 >= high || p->cell / wide / high + 1 >= deep) return refuse(why, "point %u is in a cell that is not there.", i);
        if (!is_share(p->on[0]) || !is_share(p->on[1]) || !is_share(p->on[2]) || !is_share(p->share)) return refuse(why, "point %u is not in its cell.", i);
    }
    return true;
}

/* ---- Written ---- */

struct pressed_writer {
    wchar_t *path;
    char why[REASON_ROOM];                                   /* empty as long as all was right */
    struct file_pressed head;
    struct bytes before, frames, steps;                      /* before: the file from its beginning up to the points */
    uint32_t *movers;                                        /* those that have moved so far */
    bool *has_moved;                                         /* of each node */
    int16_t (*now)[3];                                       /* room for the steps of all nodes in a frame */
    uint32_t next;                                           /* no earlier frame may come now */
};

static void put_away(struct pressed_writer *w)
{
    bytes_free(&w->before), bytes_free(&w->frames), bytes_free(&w->steps);
    free(w->path), free(w->movers), free(w->has_moved), free(w->now);
    free(w);
}

struct pressed_writer *pressed_write(const wchar_t *path, const struct character *her, struct danced danced, float rate, uint32_t frames, int trunk, struct cage_size size, const float (*built)[3],
                                     const struct pressed_point *points, int point_count, char why[REASON_ROOM])
{
    const struct file_pressed head = { checksum_in_head(her->file), danced, rate, frames, (uint32_t)trunk, (uint32_t)size.wide, (uint32_t)size.high, (uint32_t)size.deep, (uint32_t)max(point_count, 0) };
    if (!head_is_right(&head, her, why) || !built_is_right(built, cage_nodes(size), why) || !points_are_right(points, head.points, size, her, why)) return NULL;
    const size_t nodes = (size_t)cage_nodes(size);
    struct pressed_writer *w = room_for(1, sizeof *w);
    *w = (struct pressed_writer){ .path = room_for(wcslen(path) + 1, sizeof *path), .head = head, .movers = room_for(nodes, sizeof *w->movers), .has_moved = room_for(nodes, sizeof *w->has_moved), .now = room_for(nodes, sizeof *w->now) };
    wcscpy_s(w->path, wcslen(path) + 1, path);
    if (bytes_begin(&w->before) && bytes_put(&w->before, &head, sizeof head) && bytes_put(&w->before, built, nodes * sizeof *built) && bytes_put(&w->before, points, head.points * sizeof *points)) return w;
    refuse(why, "there is no memory for it.");
    put_away(w);
    return NULL;
}

bool pressed_write_frame(struct pressed_writer *w, uint32_t frame, const float (*goes)[3])
{
    const uint32_t nodes = (uint32_t)cage_nodes(size_of(&w->head));
    bool any = false;
    if (w->why[0]) return false;
    if (frame < w->next || frame >= w->head.frames) return refuse(w->why, "frame %u comes after frame %u, of %u.", frame, w->next, w->head.frames);
    w->next = frame + 1;
    for (uint32_t n = 0; n < nodes; n++) {
        bool moves = false;
        for (int k = 0; k < 3; k++) {
            const float steps = goes[n][k] / STEP;
            if (!(fabsf(steps) <= INT16_MAX)) return refuse(w->why, "in frame %u node %u goes further than %.3f m.", frame, n, STEP * INT16_MAX);
            w->now[n][k] = (int16_t)lrintf(steps);
            moves = moves || w->now[n][k];
        }
        any = any || moves;
        if (moves && !w->has_moved[n]) w->has_moved[n] = true, w->movers[w->head.movers++] = n;
    }
    if (!any) return true;
    const struct file_pressed_frame about = { frame, w->head.movers };
    bool right = bytes_put(&w->frames, &about, sizeof about);
    for (uint32_t i = 0; i < about.movers && right; i++) right = bytes_put(&w->steps, w->now[w->movers[i]], sizeof *w->now);
    w->head.pressed++;
    return right || refuse(w->why, "there is no memory for frame %u.", frame);
}

bool pressed_write_end(struct pressed_writer *w, char why[REASON_ROOM])
{
    struct bytes *b = &w->before;
    bool right = !w->why[0] || refuse(why, "%s", w->why);
    if (right) {
        memcpy(b->all + sizeof(struct file_head), &w->head, sizeof w->head);    /* now it is known how many there are */
        right = (bytes_put(b, w->movers, w->head.movers * sizeof *w->movers) && bytes_put(b, w->frames.all, w->frames.size) && bytes_put(b, w->steps.all, w->steps.size)) || refuse(why, "there is no memory for it.");
    }
    right = right && bytes_keep(b, w->path, &PRESSED_FILE, why);
    put_away(w);
    return right;
}
void pressed_write_forget(struct pressed_writer *w) { put_away(w); }

/* ---- Read ---- */

static bool frames_are_right(struct pressed_file *f, size_t *steps, char *why)
{
    const struct file_pressed *h = f->head;
    *steps = 0;
    for (uint32_t i = 0; i < h->pressed; i++) {
        const struct file_pressed_frame *one = &f->frames[i];
        if (one->frame >= h->frames || (i && one->frame <= one[-1].frame)) return refuse(why, "its frames are out of order.");
        if (one->movers > h->movers) return refuse(why, "in frame %u more nodes move than there are.", one->frame);
        f->first[i] = *steps;
        *steps += one->movers;
    }
    return true;
}

static bool movers_are_right(const uint32_t *movers, uint32_t count, uint32_t nodes, char *why)
{
    bool *is_one = room_for(nodes, sizeof *is_one), right = true;
    for (uint32_t i = 0; i < count && right; i++) {
        right = movers[i] < nodes && !is_one[movers[i]];
        if (right) is_one[movers[i]] = true;
    }
    free(is_one);
    return right || refuse(why, "a node moves twice, or is not there.");
}

static bool read_all(struct pressed_file *f, const struct character *her, struct danced danced, struct reader *r)
{
    const struct file_pressed *h = f->head = take(r, 1, sizeof *h, WHAT);
    if (!h) return false;
    if (h->made_for != checksum_in_head(her->file)) return refuse(r->why, "it was made for another version of her %s file.", her->defaults ? "outfit's" : "character's");
    if (h->danced.own != danced.own || h->danced.in_default != danced.in_default) return refuse(r->why, "it was worked out for another dance than the one that she dances now: press.exe has to do it anew.");
    if (!head_is_right(h, her, r->why)) return false;
    const int nodes = cage_nodes(size_of(h));
    if (!(f->built = take(r, (size_t)nodes, sizeof *f->built, WHAT)) || !built_is_right(f->built, nodes, r->why)) return false;
    if (!(f->points = take(r, h->points, sizeof *f->points, WHAT)) || !points_are_right(f->points, h->points, size_of(h), her, r->why)) return false;
    if (!(f->movers = take(r, h->movers, sizeof *f->movers, WHAT)) || !movers_are_right(f->movers, h->movers, (uint32_t)nodes, r->why)) return false;
    if (!(f->frames = take(r, h->pressed, sizeof *f->frames, WHAT))) return false;
    size_t steps;
    f->first = room_for(h->pressed, sizeof *f->first);       /* no more than the file has bytes for */
    if (!frames_are_right(f, &steps, r->why) || !(f->steps = take(r, steps, sizeof *f->steps, WHAT))) return false;
    return !r->left || refuse(r->why, "it goes on after its last frame.");
}

struct pressed_file *pressed_open(const wchar_t *path, const struct character *her, struct danced danced, char why[REASON_ROOM])
{
    struct reader r = { .why = why };
    struct pressed_file *f = room_for(1, sizeof *f);
    f->file = file_open(path, &PRESSED_FILE, &r);
    if (f->file && read_all(f, her, danced, &r)) return f;
    pressed_close(f);
    return NULL;
}

void pressed_close(struct pressed_file *f)
{
    if (!f) return;
    file_close(f->file);
    free(f->first);
    free(f);
}

int pressed_trunk(const struct pressed_file *f) { return (int)f->head->trunk; }
struct cage_size pressed_size(const struct pressed_file *f) { return size_of(f->head); }
const float (*pressed_built(const struct pressed_file *f))[3] { return f->built; }
const struct pressed_point *pressed_points(const struct pressed_file *f, int *count)
{
    *count = (int)f->head->points;
    return f->points;
}

/* ---- At a moment ---- */

static const struct file_pressed_frame *first_from(const struct pressed_file *f, uint32_t frame)    /* the first that is no earlier; behind the last if there is none */
{
    uint32_t low = 0, high = f->head->pressed;
    while (low < high) {
        const uint32_t middle = low + (high - low) / 2;
        if (f->frames[middle].frame < frame) low = middle + 1; else high = middle;
    }
    return &f->frames[low];
}

static void add_frame(const struct pressed_file *f, const struct file_pressed_frame *of, float share, float (*goes)[3])
{
    const int16_t (*steps)[3] = &f->steps[f->first[of - f->frames]];
    for (uint32_t i = 0; i < of->movers; i++) for (int k = 0; k < 3; k++) goes[f->movers[i]][k] += share * STEP * (float)steps[i][k];
}

bool pressed_at(const struct pressed_file *f, double seconds, float share, float (*goes)[3])
{
    const struct file_pressed_frame *const end = f->frames + f->head->pressed;
    if (!f->head->pressed || !(share > 0)) return false;
    const double at = fmax(fmin(seconds * f->head->rate, (double)f->head->frames - 1), 0);    /* before its beginning and beyond its end she stays as she is there */
    const uint32_t before = (uint32_t)at;
    const float share_of_next = (float)(at - before);
    const struct file_pressed_frame *one = first_from(f, before), *next = one;
    if (one < end && one->frame == before) next++; else one = NULL;
    if (next >= end || next->frame != before + 1 || !(share_of_next > 0)) next = NULL;
    if (!one && !next) return false;
    memset(goes, 0, (size_t)cage_nodes(size_of(f->head)) * sizeof *goes);
    if (one) add_frame(f, one, share * (1 - share_of_next), goes);
    if (next) add_frame(f, next, share * share_of_next, goes);
    return true;
}
