/* bone_name.c: what the game calls the bones of its characters, and what of that is the same for all of them.
 * In:     the name of a bone
 * Out:    what it is called whoever has it, and on which side it is
 * Test:   tests/6_check/test_check.c */
#include "bone_name.h"
#include <string.h>

static const char OF_THE_BODY[] = "Bip";    /* so begins every bone of the body itself; a number follows */

static const char *behind_number(const char *bone)
{
    if (strncmp(bone, OF_THE_BODY, sizeof OF_THE_BODY - 1)) return NULL;
    bone += sizeof OF_THE_BODY - 1;
    return bone + strspn(bone, "0123456789");
}

const char *name_on_body(const char *bone)
{
    const char *behind = behind_number(bone);
    return behind && *behind == ' ' ? behind + 1 : NULL;
}

bool carries_all_of_her(const char *bone)
{
    const char *behind = behind_number(bone);
    return behind && !*behind;
}

bool is_of_body(const char *bone) { return behind_number(bone) != NULL; }
bool name_ends(const char *name, const char *end) { size_t n = strlen(name), of_end = strlen(end); return n >= of_end && !strcmp(name + n - of_end, end); }
bool is_left(const char *bone) { return strstr(bone, " L ") || strstr(bone, "_L_"); }

bool name_fits(const char *name, const char *asked)
{
    for (; *asked != '*'; name++, asked++) {
        if (*asked != '?' && *asked != *name) return false;
        if (!*name) return !*asked;
    }
    while (*asked == '*') asked++;
    for (;; name++) {
        if (name_fits(name, asked)) return true;
        if (!*name) return false;
    }
}
