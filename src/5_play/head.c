/* head.c: which way a head looks.
 * In:     a part of a character, and where her bones are
 * Out:    where the head is that the part belongs to, and where its front, left and top are
 * Test:   tests/5_play/test_face.c */
#include "head.h"

static struct vector way_of(const struct matrix *bone, struct vector v)
{
    float way[3];
    for (int i = 0; i < 3; i++) way[i] = bone->row[i][0] * v.x + bone->row[i][1] * v.y + bone->row[i][2] * v.z;
    return (struct vector){ way[0], way[1], way[2] };
}

struct head_values head_of(const struct part *part, const struct matrix *places)
{
    if (part->head->head == NO_BONE) return (struct head_values){ 0 };
    const struct matrix *bone = &places[part->head->head];
    struct head_values head = { .place = { bone->row[0][3], bone->row[1][3], bone->row[2][3] }, .faces = unit_vector(way_of(bone, part->head->faces)) };
    head.left = unit_vector(cross(head.faces, way_of(bone, part->head->top)));
    head.top = cross(head.left, head.faces);
    return head;
}
