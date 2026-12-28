/* mirror.c: the kind of change in which she does with her left what she did with her right, and the other way about.
 * In:     nothing, or the frame whose middle she is mirrored about
 * Out:    her mirror picture, on an upright plane through her own middle, so that she stays where she was and faces about as she did
 * Test:   tests/2_change/test_change.c
 *
 * A bone and the one on her other side need not have their axes alike. So it is not their numbers that are mirrored, but how each is turned from how she was built, and
 * as built she is her own mirror picture. What is not, hair and clothes with one side only, goes along with what it hangs on. */
#include "kinds.h"
#include "memory.h"
#include <stdlib.h>

/* The plane: a place on it, and the way she faces on it. Without a frame that says it, she faces about as before at both ends of the change, however she turns between them;
 * and as lay.c leads her from where she was to where she was then, the place does not matter. */
static bool find_middle(struct change *c, struct posed *p, struct vec *at, struct quat *faces, char *why)
{
    int hips = c->her->s.is[HIPS], frame = 0;
    double begins, ends;
    if (c->line->about == NOT_SAID) {
        posed_take(p, c->was, c->count - 1);
        ends = body_faces(&c->her->s, p->round[hips], hips);
        posed_take(p, c->was, 0);
        begins = body_faces(&c->her->s, p->round[hips], hips);
        *faces = turn_up(begins + same_round(ends - begins) / 2);
    } else {
        if (!change_about(c, NO_FRAME, &frame, why)) return false;
        change_pose_at(c, frame, p);
        *faces = turn_up(body_faces(&c->her->s, p->round[hips], hips));
    }
    *at = (struct vec){ p->at[hips].x, 0, p->at[hips].z };
    return true;
}

static struct vec beside(struct vec v) { return (struct vec){ -v.x, v.y, v.z }; }
static struct quat turned_beside(struct quat q) { return (struct quat){ q.x, -q.y, -q.z, q.w }; }

static bool make_mirror(struct change *c, const char *words, char *why)
{
    const struct skeleton *s = &c->her->s;
    const int *partner = c->her->partner;
    struct posed p;
    struct vec middle = { 0 };
    struct quat faces = NO_TURN, *round = room_for(s->count, sizeof *round), *mirrored = room_for(s->count, sizeof *mirrored);
    int hips = s->is[HIPS];
    posed_begin(&p, s);
    bool right = (!words[0] || refuse(why, "mirror needs %s", c->kind->needs)) && find_middle(c, &p, &middle, &faces, why);
    for (int f = 0; right && f < c->count; f++) {
        posed_take(&p, c->was, f);
        for (int i = 0; i < s->count; i++) round[i] = s->parent[i] < 0 ? p.turn[i] : both(round[s->parent[i]], p.turn[i]);    /* all of them, not only the body's */
        for (int i = 0; i < s->count; i++) {         /* a parent before its children */
            int on = s->parent[i], from = partner[i];
            struct quat above = on < 0 ? NO_TURN : c->her->part[on] == OF_NO_PART ? round[on] : mirrored[on];
            if (c->her->part[i] == OF_NO_PART) { mirrored[i] = round[i]; continue; }
            if (from < 0 || (on >= 0 && c->her->part[on] != OF_NO_PART && partner[on] != s->parent[from])) { mirrored[i] = both(above, p.turn[i]); continue; }
            struct quat goes = both(back(faces), both(round[from], back(s->round[from])));    /* from how she was built, as whoever looks along the plane sees it */
            mirrored[i] = unit_quat(both(faces, both(turned_beside(goes), s->round[i])));
            if (c->to->turns[i]) c->to->turns[i][f] = unit_quat(both(back(above), mirrored[i]));
            if (!c->to->places[i]) continue;
            if (i == hips) {
                struct vec at = plus(middle, turn_vec(faces, beside(turn_vec(back(faces), minus(p.at[hips], middle)))));
                body_put_place(&p, hips, at);
                c->to->places[i][f] = p.place[hips];
            } else {                                 /* a small bone goes from its place beside the joint as the other one does */
                struct vec off = turn_vec(s->round[s->parent[from]], minus(p.place[from], s->place[from]));
                c->to->places[i][f] = plus(s->place[i], turn_vec(back(s->round[on]), beside(off)));
            }
        }
    }
    posed_end(&p);
    free(round);
    free(mirrored);
    return right;
}
const struct kind KIND_MIRROR = { "mirror", "nothing more; about names the frame whose middle she is mirrored about; without it she is led back to where she has to be at the end", AT_KEY_POSE, SOFTLY, FEET_GO_OVER, make_mirror, .goes_by_a_pose = true };
