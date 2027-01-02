/* 10_lindverne_on_cue.c: a stretch of the dance in code: wishes, carried out from top to bottom, each on what those above it made.
 * In:     the dancers, moves and shapes of hands by name, names.h, and the words of src/shared/dance_words.h
 * Out:    these wishes, for all programs that read the dance, in the place where the_dance.c has wishes(lindverne_on_cue)
 * Test:   tests/shared/test_whole_dance.c */
#include "names.h"

WISHES(lindverne_on_cue)
{
    /* The owner: Lindverne's arms "are not complete", for want of time, and "Lindy moves when Dracaena points at her."
     * So she holds her pose until Dracaene's point comes to her, about 1230, and answers it: chin and head first, then turn and step in less time than before, so that she faces the audience when she always did. */
    done(time       (LINDVERNE, BODY,      frames(1214, 1262), seen_in(frames(1222, 1241)), comes_in(frames(1229, 1244))));
    done(turn       (LINDVERNE, HEAD,      frames(1228, 1250), about(UP, -12), ease(9, 13)));
    done(turn       (LINDVERNE, HEAD,      frames(1228, 1244), about(OWN_LEFT, -7), ease(7, 9)));

    /* Up over the brow in one arc as she turns, then wide open to the end, the elbows first and the hands last; they settle a little and stay alive. From there the right arm goes straight to where bar 15 has it, so that only the left one has to cross. */
    /* As the left arm crosses, it had its elbow folded until now, and unfolding that would twist the forearm too far. So it sets out from the open arm of bar 15 instead; where it goes, the table says. */
    done(take       (LINDVERNE, LEFT_ARM,  frames(1266, 1305), done_in(frames(1332, 1371)), ease(18, 18)));
    done(through    (LINDVERNE, LEFT_ARM,  frames(1214, 1310), table("22_lindverne_in_verse_1/tables/Lindverne-left.txt"), ease(6, 4)));
    done(through    (LINDVERNE, RIGHT_ARM, frames(1214, 1310), table("22_lindverne_in_verse_1/tables/Lindverne-right.txt"), ease(6, 4)));
    /* Fingers stay a little curled while the arms travel, and fan out as they land. */
    done(fingers    (LINDVERNE, HANDS,     frames(1236, 1262), bent(four_fingers(24, 20), spread(4), thumb(22, 18, 10, 12)), ease(10, 12)));
    done(fingers    (LINDVERNE, HANDS,     frames(1252, 1300), bent(four_fingers(-6, 6), spread(14), thumb(46, 10, 2, 4)), ease(12, 20)));
    done(soft_hands (LINDVERNE, HANDS,     frames(1216, 1310), 11, ease(6, 4)));
    done(soft_elbows(LINDVERNE, ARMS,      frames(1216, 1310), 16, ease(6, 4)));

    /* The owner of Lindverne's head: "Lindy can be like Eldreda, where her head can tilt and recover, and loop." And of how it then was: "tune down a bit, I felt like the tilt is too much, need to be calmer".
     * So it comes upright on beats 2 and 4 and tips back to her right on 1 and 3, as Eldreda's does and no further than hers; the table says by how much beside the head as it was. The nod comes some frames after the tilt, so that the head goes in a loop. */
    done(turn       (LINDVERNE, HEAD,      frames(1462, 1650), tilts("22_lindverne_in_verse_1/tables/head-Lindverne.txt"), ease(4, 4)));
    done(turn       (LINDVERNE, HEAD,      frames(1486, 1532), about(LEFT, 4.5), ease(24, 22)));
    done(turn       (LINDVERNE, HEAD,      frames(1534, 1578), about(LEFT, 2.5), ease(22, 22)));
    done(turn       (LINDVERNE, HEAD,      frames(1580, 1624), about(LEFT, 2.5), ease(22, 22)));
    done(turn       (LINDVERNE, HEAD,      frames(1601, 1643), about(LEFT, -2), ease(21, 21)));
}
