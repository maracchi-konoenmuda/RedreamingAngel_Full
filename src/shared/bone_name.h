/* bone_name.h: what the game calls the bones of its characters, and what of that is the same for all of them.
 * In:     the name of a bone
 * Out:    what it is called whoever has it, and on which side it is
 * Test:   tests/6_check/test_check.c */
#pragma once
#include <stdbool.h>

enum { LEFT, RIGHT, SIDES };                             /* always her own */

extern const char OF_ALL[];                               /* "Bip": so begins the name of every bone of the body itself; a number follows */
const char *name_on_body(const char *bone);              /* L Hand for Bip001 L Hand; NULL for what is not a bone of the body itself, such as hair */
bool carries_all_of_her(const char *bone);              /* whether it is the one at her hips on which all others hang: Bip001 */
bool is_of_body(const char *bone);                       /* that one, and all of the body itself */
bool is_left(const char *bone);
bool name_ends(const char *name, const char *end);
bool name_fits(const char *name, const char *asked);     /* asked: a name in which * stands for any letters, or none, and ? for one */
