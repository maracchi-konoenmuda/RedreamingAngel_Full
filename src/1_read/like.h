/* like.h: an earlier reading, read again by its own outlines: does the same come out?
 * In:     the folder of the earlier reading, when it begins, and whose outline comes first; the readings that were made again
 * Out:    <dancer> earlier.reading, compared.txt, and yes or no
 * Test:   tests/1_read/test_like.c */
#pragma once
#include "earlier.h"
#include "people.h"
#include "plan.h"
#include "task.h"
#include "work.h"

/* from: seconds; order: the dancers with commas between them; name: of its folder. */
bool like_plan(struct earlier *e, const wchar_t *folder, double from, const wchar_t *order, const struct dance_text *text, struct stretch *s, char name[TEXT_ROOM], char why[REASON_ROOM]);
bool like_compare(const struct earlier *e, const struct outlines *o, const struct lens *lens, const struct work *work, wchar_t readings[][PATH_ROOM], char why[REASON_ROOM]);
