/* made_up_egg.h: a round, closed surface for a made-up dancer, for the tests that ask how near something is to her as she is drawn.
 * In:     its middle and how wide it is, in metres, as she is built; a part with room for its points
 * Out:    the part, with points and triangles */
#pragma once

/* A closed surface like an egg, whose triangles all look outwards. */
static void make_egg(struct hung *part, struct place middle, struct place wide)
{
    enum { DOWN = 16, ROUND = 24 };
    part->count = part->triangles = 0;
    part->corners = malloc(2 * DOWN * ROUND * sizeof *part->corners);
    for (int d = 0; d <= DOWN; d++) for (int r = 0; r < ROUND; r++) {
        double down = d * 3.14159265358979 / DOWN, round = r * 2 * 3.14159265358979 / ROUND;
        part->at[part->count++] = sum(middle, (struct place){ wide.x * sin(down) * sin(round), wide.y * cos(down), wide.z * sin(down) * cos(round) });
    }
    for (int d = 0; d < DOWN; d++) for (int r = 0; r < ROUND; r++) {
        int a = d * ROUND + r, b = d * ROUND + (r + 1) % ROUND, two[2][3] = { { a, a + ROUND, b }, { b, a + ROUND, b + ROUND } };
        for (int i = 0; i < 2; i++) {
            struct place p = part->at[two[i][0]], q = part->at[two[i][1]], s = part->at[two[i][2]];
            if (times_each(square_to(off(q, p), off(s, p)), off(by(sum(sum(p, q), s), 1 / 3.0), middle)) < 0) { int kept = two[i][1]; two[i][1] = two[i][2]; two[i][2] = kept; }
            memcpy(part->corners[part->triangles++], two[i], sizeof two[i]);
        }
    }
}
