/* hall_part.c: reads one part of the set, and turns it into the dance's axes.
 * In:     an .obj file: places, normals and places in the textures, a group for each material, and triangles
 * Out:    its vertices and triangles in the dance's axes, or in plain words what is wrong in it
 * Test:   tests/5_play/test_hall_files.c
 *
 * The files have y up and the back of the stage at +z; the dance has the audience there. So z changes its sign, here and nowhere else. With it a triangle's
 * corners go the other way round, but the set is seen from both sides, and which way a surface faces is said by who looks at it. */
#include "hall_part.h"
#include "hall_list.h"
#include "hall_text.h"

static const float FURTHEST = 1e5f;        /* m; no hall is so large, so the file is wrong */

struct reading { struct hall_list places, normals, uvs, corners; };

static bool numbers(const char *n, float *to, int count)
{
    for (int i = 0; i < count; i++) {
        char *end;
        to[i] = strtof(n, &end);
        if (end == n || !(fabsf(to[i]) <= FURTHEST)) return false;
        n = end;
    }
    return true;
}

/* "f 3/3/3 2/2/2 1/1/1": the three numbers of a corner are always the same in the game's files. */
static bool take_triangle(struct hall_list *corners, const char *n)
{
    uint c[3];
    for (int i = 0; i < 3; i++) {
        char *end;
        unsigned long value = strtoul(n, &end, 10);
        if (end == n || !value) return false;
        c[i] = (uint)value - 1;
        n = end + strcspn(end, " \r\n");
    }
    hall_add(corners, c, 3, sizeof *c);
    return true;
}

static bool take_line(struct reading *r, struct hall_part *p, const char *line)
{
    float v[3];
    if (line[0] == 'v' && (line[1] == ' ' || line[1] == 'n')) {
        if (!numbers(line + 2, v, 3)) return false;
        hall_add(line[1] == ' ' ? &r->places : &r->normals, &(float3){ v[0], v[1], -v[2] }, 1, sizeof(float3));
    } else if (line[0] == 'v' && line[1] == 't') {
        if (!numbers(line + 2, v, 2)) return false;
        hall_add(&r->uvs, &(float2){ v[0], 1 - v[1] }, 1, sizeof(float2));    /* our pictures begin at the top */
    } else if (line[0] == 'g') {
        if (p->groups && r->corners.count == p->group[p->groups - 1].first) return true;    /* the one before was a name for all of it, and has no triangles */
        if (p->groups == MOST_GROUPS) return false;
        p->group[p->groups++].first = (uint)r->corners.count;
    } else if (line[0] == 'f') {
        if (!p->groups) p->groups = 1;
        return take_triangle(&r->corners, line + 1);
    }
    return true;
}

static bool put_together(const struct reading *r, struct hall_part *p, const char *name, int groups, char why[REASON_ROOM])
{
    const uint count = (uint)r->places.count;
    if (!count || count != r->normals.count || count != r->uvs.count) return refuse(why, "%s: it has %zu places, %zu normals and %zu places in the textures, and there have to be as many of each.", name, r->places.count, r->normals.count, r->uvs.count);
    if (p->groups != groups) return refuse(why, "%s: it has triangles for %d materials, and %d are needed.", name, p->groups, groups);
    const uint *corners = r->corners.at;
    for (size_t i = 0; i < r->corners.count; i++) if (corners[i] >= count) return refuse(why, "%s: a triangle asks for place %u of %u.", name, corners[i] + 1, count);
    for (int i = 0; i < groups; i++) {
        p->group[i].count = (i + 1 < groups ? p->group[i + 1].first : (uint)r->corners.count) - p->group[i].first;
        if (!p->group[i].count) return refuse(why, "%s: its material %d has no triangles.", name, i + 1);
    }
    p->vertices = room_for(count, sizeof *p->vertices);
    for (uint i = 0; i < count; i++) p->vertices[i] = (struct hall_vertex){ ((float3 *)r->places.at)[i], ((float3 *)r->normals.at)[i], ((float2 *)r->uvs.at)[i] };
    p->vertex_count = count;
    return true;
}

bool hall_part_read(const wchar_t *folder, const char *name, int groups, struct hall_part *p, char why[REASON_ROOM])
{
    struct reading r = { 0 };
    *p = (struct hall_part){ 0 };
    char *text = hall_text(folder, name, why);
    if (!text) return false;
    bool right = true;
    int number = 0;
    for (const char *line = text; right && *line; line += strcspn(line, "\n"), line += *line == '\n') {
        number++;
        right = take_line(&r, p, line);
    }
    if (!right) refuse(why, "%s: line %d cannot be understood.", name, number);
    free(text);
    right = right && put_together(&r, p, name, groups, why);
    hall_list_free(&r.places);
    hall_list_free(&r.normals);
    hall_list_free(&r.uvs);
    p->corners = r.corners.at;
    p->corner_count = (uint)r.corners.count;
    if (!right) hall_part_free(p);
    return right;
}

void hall_part_free(struct hall_part *p)
{
    free(p->vertices);
    free(p->corners);
    *p = (struct hall_part){ 0 };
}
