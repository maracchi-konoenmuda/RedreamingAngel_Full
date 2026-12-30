/* foot_table.h: where the dancers' feet point in the rehearsal video, stand by stand, as it was measured in the picture by hand.
 * In:     where-the-feet-point.csv beside the studio's camera. Its first line names the columns: first,last,dancer,own foot,stands or air,degrees,sure. first and last are frames of the
 *         timeline; own foot is left or right; degrees are 0 to the audience, more than 0 to the audience's right; sure is marked where marks in the picture say it, eye where somebody
 *         looked, and hidden where nobody can tell
 * Out:    the stands in it; what it says of feet in the air is left out, as these turn on
 * Test:   tests/6_check/test_feet_point.c
 *
 * The reading of the video cannot be used for it: it pulls feet that are turned out back to the front by 15 to 40 degrees. */
#pragma once
#include "dance_text.h"

enum foot_told { FOOT_MARKED, FOOT_BY_EYE, FOOT_HIDDEN };
struct foot_stand { struct frames frames; int dancer, side; enum foot_told told; double points; };    /* frames of the timeline; points: degrees */
struct foot_table { struct foot_stand *stands; int count; char why[REASON_ROOM]; };    /* count 0: there is no such file; why: what is wrong with it, or empty */

void foot_table_open(const struct dance_text *text, const wchar_t *data, struct foot_table *table);
void foot_table_free(struct foot_table *table);
