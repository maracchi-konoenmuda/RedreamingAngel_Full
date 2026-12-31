/* 5_post_chorus_1.c: a stretch of the dance in code of which nothing is carried out any more: its wishes are in the dance already, and stand here in done( ), to be read.
 * In:     the dancers, moves and shapes of hands by name, names.h, and the words of src/shared/dance_words.h
 * Out:    nothing, until a call stands here outside of done( ) again: it would be carried out in the place where the_dance.c has wishes(post_chorus_1)
 * Test:   tests/shared/test_whole_dance.c */
#include "names.h"

WISHES(post_chorus_1)
{
    /* ---- Post-chorus 1, bars 49 to 52, frames 4437 to 4805 ---- */
    /* Places. Eldreda stands in the middle and clearly in front while she offers, the two behind her further out and further back */
    done(place       (ELDREDA,   BODY,       frames(4498, 4802), to(LEFT, 0.07, FRONT, 0.32), ease(112, 112)));
    done(place       (LINDVERNE, BODY,       frames(4498, 4802), to(LEFT, 0.13, FRONT, 0.08), ease(112, 112)));
    done(place       (DRACAENE,  BODY,       frames(4498, 4802), to(LEFT, 0.1, BACK, 0.12), ease(100, 112)));
    done(place       (ELDREDA,   HIPS,       frames(4600, 4690), to(UP, 0.04), ease(14, 24)));
    /* Places over the border: Lindverne in the middle and in front; they go in the change of place of bar 54 */
    done(place       (ELDREDA,   BODY,       frames(4684, 5060), to(RIGHT, 0.02, FRONT, 0.09), ease(114, 192)));
    done(place       (LINDVERNE, BODY,       frames(4684, 5060), to(LEFT, 0.18, FRONT, 0.16), ease(150, 192)));
    done(place       (DRACAENE,  BODY,       frames(4684, 5060), to(RIGHT, 0.01, BACK, 0.14), ease(114, 192)));
    /* One way over the whole change of place, and no stop and go between two steps */
    done(steady      (ALL,       HIPS,       frames(4494, 4640), within(0.05, 0), level(), ease(16, 40)));
    done(steady      (ALL,       HIPS,       frames(4676, 4830), within(0.05, 0), level(), ease(16, 40)));
    /* Dracaene walks behind the two others: upright, with low feet, and lands with the dancer */
    done(time        (DRACAENE,  BODY,       frames(4540, 4620), seen_in(frames(4572, 4588)), comes_in(frames(4570, 4598))));
    done(place       (DRACAENE,  HIPS,       frames(4554, 4587), to(BACK, 0.045), ease(15, 16)));
    done(take        (DRACAENE,  parts(HIPS, CHEST, HEAD, ARMS), frames(4744, 4792), done_in(frames(4744, 4752))));
    done(place       (DRACAENE,  HIPS,       frames(4744, 4790), to(UP, 0.14, BACK, 0.05), ease(15, 15)));
    /* Her left foot passes the standing leg with the dancer's. */

    done(earlier     (DRACAENE,  LEFT_LEG,   frames(4726, 4760), 3, at(frame(4743))));
    done(place       (DRACAENE,  LEFT_LEG,   frames(4730, 4772), to(DOWN, 0.08), ease(14, 10)));
    done(planted     (DRACAENE,  RIGHT_LEG,  frames(4744, 4776), frame(4747), ease(4, 10)));
    done(place       (DRACAENE,  RIGHT_LEG,  frames(4762, 4789), to(UP, 0.07, BACK, 0.05), ease(9, 9)));
    done(place       (DRACAENE,  LEFT_LEG,   frames(4800, 4852), to(DOWN, 0.015), ease(8, 10)));
    /* Lindverne shows the sole before her first step; her left foot stays low behind; the toes up as she gathers */
    /* One glide each time, where the read hips stop between two steps and then dash. */
    done(place       (LINDVERNE, HIPS,       frames(4555, 4591), to(LEFT, 0.05), ease(17, 17)));
    done(place       (LINDVERNE, HIPS,       frames(4684, 4728), to(FRONT, 0.06), ease(22, 20)));
    done(place       (LINDVERNE, HIPS,       frames(4712, 4750), to(BACK, 0.025), ease(17, 19)));
    done(roll        (LINDVERNE, RIGHT_FOOT, frames(4690, 4722), over(TOES_UP, 16), ease(10, 14)));
    done(earlier     (LINDVERNE, LEFT_LEG,   frames(4706, 4742), 4, at(frame(4724))));
    done(place       (LINDVERNE, LEFT_LEG,   frames(4716, 4758), to(DOWN, 0.12), ease(14, 14)));
    done(step        (LINDVERNE, LEFT_LEG,   frames(4738, 4762), frames(4740, 4759), halfway(UP, 0.01)));
    /* Lindverne crosses behind Eldreda tall, on legs that are nearly straight, and not in a lunge. */
    /* and forward a hip's width apart: each foot on its own side */
    done(place       (LINDVERNE, RIGHT_LEG,  frames(4694, 4780), to(LEFT, 0.07), ease(18, 14)));
    done(place       (LINDVERNE, RIGHT_LEG,  frames(4697, 4721), to(DOWN, 0.08), ease(8, 8)));
    done(place       (LINDVERNE, LEFT_LEG,   frames(4728, 4760), to(RIGHT, 0.08), ease(17, 13)));
    /* Eldreda stays tall in the wide step, and draws the left foot back on its heel */
    done(place       (ELDREDA,   HIPS,       frames(4700, 4742), to(UP, 0.05), ease(16, 18)));
    done(roll        (ELDREDA,   LEFT_FOOT,  frames(4754, 4794), over(TOES_UP, 9), ease(11, 16)));
    done(steady      (LINDVERNE, HIPS,       frames(4498, 4622), within(0.04, 0), level(), ease(16, 20)));
    done(steady      (DRACAENE,  HIPS,       frames(4544, 4622), within(0.05, 0), level(), ease(12, 20)));
    /* Dracaene opens her arms overhead at 4443, and lays her face into the flower of both hands */
    done(turn        (DRACAENE,  ARMS,       frames(4430, 4458), about(LEFT, -20), ease(12, 13)));
    done(place       (DRACAENE,  ARMS,       frames(4433, 4460), to(FRONT, 0.1, DOWN, 0.02), ease(11, 14)));
    done(place       (DRACAENE,  RIGHT_ARM,  frames(4430, 4458), to(LEFT, 0.045, UP, 0.005), ease(11, 10)));
    done(place       (DRACAENE,  LEFT_ARM,   frames(4430, 4456), to(LEFT, 0.02, DOWN, 0.01), ease(11, 10)));
    done(turn        (DRACAENE,  HEAD,       frames(4452, 4502), about(FRONT, -8), ease(14, 14)));
    done(turn        (DRACAENE,  HEAD,       frames(4452, 4502), about(LEFT, -20), ease(14, 14)));
    done(place       (DRACAENE,  LEFT_ARM,   frames(4448, 4506), to(OWN_LEFT, 0.11, UP, 0.01), ease(8, 14)));
    done(place       (DRACAENE,  RIGHT_ARM,  frames(4448, 4506), to(OWN_RIGHT, 0.08, UP, 0.01), ease(8, 14)));
    done(place       (DRACAENE,  LEFT_ARM,   frames(4456, 4500), to(OWN_RIGHT, 0.1, UP, 0.01), ease(14, 14)));
    done(place       (DRACAENE,  RIGHT_ARM,  frames(4456, 4500), to(OWN_RIGHT, 0.005, DOWN, 0.02, OWN_BACK, 0.02), ease(14, 14)));
    done(earlier     (DRACAENE,  ARMS,       frames(4448, 4474), 2, at(frame(4453))));
    done(palm        (DRACAENE,  LEFT_HAND,  frames(4438, 4512), looks(OWN_RIGHT, OWN_RIGHT, UP), point(UP, UP, OWN_LEFT), ease(20, 18)));
    done(palm        (DRACAENE,  RIGHT_HAND, frames(4438, 4512), looks(UP, UP, OWN_LEFT), point(OWN_RIGHT, OWN_RIGHT, UP, UP), ease(20, 18)));
    done(palm        (DRACAENE,  LEFT_HAND,  frames(4425, 4458), looks(UP, UP, OWN_RIGHT), point(OWN_LEFT, OWN_LEFT, UP), ease(14, 9)));
    done(palm        (DRACAENE,  RIGHT_HAND, frames(4425, 4458), looks(UP, UP, OWN_LEFT), point(OWN_RIGHT, OWN_RIGHT, UP), ease(14, 10)));
    done(fingers     (DRACAENE,  HANDS,      frames(4429, 4512), FLOWER49, ease(12, 12)));
    /* Dracaene the statue: the chest back, the chin up, then she sinks into the knees with the hips ahead */
    done(turn        (DRACAENE,  parts(CHEST, HEAD), frames(4596, 4698), about(FRONT, -12), ease(24, 20)));
    done(place       (DRACAENE,  HIPS,       frames(4600, 4694), to(RIGHT, 0.05), ease(22, 16)));
    /* Low hands of who accompanies: the wrist bent back, the palm to the floor, flat fingers outwards */
    done(palm        (DRACAENE,  LEFT_HAND,  frames(4506, 4740), looks(DOWN), point(OWN_LEFT, OWN_LEFT, OWN_FRONT), ease(14, 16)));
    done(palm        (DRACAENE,  RIGHT_HAND, frames(4506, 4606), looks(DOWN), point(OWN_RIGHT, OWN_RIGHT, OWN_FRONT), ease(14, 16)));
    done(fingers     (DRACAENE,  HANDS,      frames(4502, 4812), FLAT49, ease(14, 8)));
    done(palm        (DRACAENE,  RIGHT_HAND, frames(4590, 4712), looks(DOWN), point(LEFT), ease(16, 14)));
    done(fingers     (DRACAENE,  RIGHT_HAND, frames(4704, 4768), LOOSE49, ease(22, 18)));
    done(fingers     (DRACAENE,  LEFT_HAND,  frames(4724, 4778), SOFT49, ease(16, 18)));
    done(turn        (DRACAENE,  RIGHT_ARM,  frames(4590, 4712), about(FRONT, 5), ease(18, 18)));
    done(palm        (DRACAENE,  LEFT_HAND,  frames(4724, 4812), looks(DOWN), point(RIGHT), ease(16, 8)));
    done(palm        (DRACAENE,  RIGHT_HAND, frames(4700, 4812), looks(DOWN), point(OWN_RIGHT, OWN_FRONT), ease(16, 8)));
    done(turn        (DRACAENE,  LEFT_ARM,   frames(4772, 4812), about(FRONT, -10), ease(14, 8)));
    done(turn        (LINDVERNE, RIGHT_ARM,  frames(4590, 4720), about(FRONT, 7), ease(20, 20)));
    done(palm        (LINDVERNE, LEFT_HAND,  frames(4530, 4724), looks(DOWN, DOWN, DOWN, OWN_FRONT), point(RIGHT, RIGHT, RIGHT, DOWN), ease(20, 16)));
    done(palm        (LINDVERNE, RIGHT_HAND, frames(4530, 4724), looks(DOWN), point(OWN_RIGHT, OWN_RIGHT, OWN_RIGHT, OWN_FRONT), ease(20, 16)));
    done(palm        (LINDVERNE, RIGHT_HAND, frames(4530, 4570), looks(FRONT, DOWN), point(LEFT), ease(11, 16)));
    done(place       (LINDVERNE, RIGHT_ARM,  frames(4526, 4546), to(OWN_RIGHT, 0.03, FRONT, 0.02), ease(8, 9)));
    done(fingers     (LINDVERNE, HANDS,      frames(4524, 4612), LOOSE49, ease(12, 40)));
    done(fingers     (LINDVERNE, HANDS,      frames(4560, 4726), FLAT49, ease(40, 18)));
    done(turn        (LINDVERNE, LEFT_ARM,   frames(4590, 4720), about(FRONT, -11), ease(20, 20)));
    done(turn        (ELDREDA,   RIGHT_ARM,  frames(4712, 4812), about(FRONT, 5), ease(20, 8)));
    done(palm        (ELDREDA,   LEFT_HAND,  frames(4724, 4812), looks(DOWN), point(OWN_LEFT, OWN_LEFT, OWN_FRONT), ease(16, 8)));
    done(palm        (ELDREDA,   RIGHT_HAND, frames(4724, 4812), looks(DOWN), point(OWN_RIGHT, OWN_RIGHT, OWN_FRONT), ease(16, 8)));
    done(fingers     (ELDREDA,   HANDS,      frames(4718, 4812), PRESS49, ease(16, 8)));
    /* Eldreda's two loose fists lie side by side right under the chin, wrist at wrist, and not one in the other. */
    /* One flat hand over the other, pushed far out to the front; there they part and open, the right one palm up until the arm is long. */
    done(place       (ELDREDA,   RIGHT_ARM,  frames(4600, 4684), to(OWN_RIGHT, 0.05, UP, 0.13), ease(16, 36)));
    done(place       (ELDREDA,   LEFT_ARM,   frames(4600, 4684), to(OWN_LEFT, 0.04, UP, 0.12), ease(16, 36)));
    done(palm        (ELDREDA,   RIGHT_HAND, frames(4600, 4652), looks(UP), point(OWN_LEFT, OWN_LEFT, OWN_FRONT), ease(16, 18)));
    done(palm        (ELDREDA,   LEFT_HAND,  frames(4600, 4652), looks(UP), point(OWN_FRONT, OWN_FRONT, OWN_RIGHT), ease(16, 18)));
    done(palm        (ELDREDA,   LEFT_HAND,  frames(4634, 4672), looks(UP, UP, OWN_FRONT), point(OWN_FRONT, OWN_LEFT), ease(18, 20)));
    done(place       (LINDVERNE, LEFT_ARM,   frames(4576, 4618), to(LEFT, 0.07, DOWN, 0.02), ease(16, 20)));
    /* As the arms are long the left palm turns to the audience and down, and the right hand turns over and hangs as a wing, its back on top; up again in the flick. */
    done(palm        (ELDREDA,   LEFT_HAND,  frames(4652, 4706), looks(OWN_FRONT, DOWN), point(OWN_LEFT, OWN_LEFT, OWN_LEFT, DOWN), ease(16, 10)));
    done(palm        (ELDREDA,   LEFT_HAND,  frames(4695, 4722), looks(RIGHT, RIGHT, FRONT), point(UP, UP, OWN_LEFT), ease(10, 12)));
    done(place       (ELDREDA,   RIGHT_ARM,  frames(4632, 4690), to(OWN_RIGHT, 0.06), ease(20, 22)));
    done(turn        (ELDREDA,   RIGHT_ARM,  frames(4634, 4666), about(FRONT, -25), ease(12, 16)));
    done(palm        (ELDREDA,   RIGHT_HAND, frames(4630, 4680), looks(UP, UP, UP, OWN_FRONT), point(OWN_FRONT, OWN_RIGHT), ease(22, 22)));
    done(palm        (ELDREDA,   RIGHT_HAND, frames(4657, 4708), looks(DOWN, DOWN, DOWN, OWN_LEFT), point(OWN_RIGHT, OWN_RIGHT, OWN_RIGHT, DOWN), ease(15, 12)));
    done(palm        (ELDREDA,   RIGHT_HAND, frames(4695, 4722), looks(OWN_FRONT, UP), point(OWN_RIGHT, UP), ease(10, 12)));
    done(fingers     (ELDREDA,   HANDS,      frames(4582, 4618), LOOSE49, ease(14, 14)));
    done(fingers     (ELDREDA,   HANDS,      frames(4656, 4722), WAVE49, ease(18, 18)));
    done(fingers     (ELDREDA,   HANDS,      frames(4700, 4744), bent(ring_finger(48, 42), little_finger(50, 42)), ease(14, 18)));
    done(fingers     (ELDREDA,   HANDS,      frames(4704, 4746), bent(index_finger(34, 34), middle_finger(42, 40), thumb(30, 22, 20, 20)), ease(14, 18)));
    /* Lindverne throws both arms open to the sky, hit 4806, top 4812 */
    done(turn        (LINDVERNE, parts(CHEST, HEAD), frames(4790, 4838), about(LEFT, -7), ease(16, 18)));
    done(turn        (LINDVERNE, ARMS,       frames(4772, 4838), about(LEFT, -20), ease(22, 18)));
    done(place       (LINDVERNE, ARMS,       frames(4784, 4836), to(FRONT, 0.06), ease(18, 18)));
    done(turn        (LINDVERNE, LEFT_ARM,   frames(4788, 4842), about(UP, -11), ease(14, 18)));
    done(turn        (LINDVERNE, RIGHT_ARM,  frames(4788, 4842), about(UP, 11), ease(14, 18)));
    done(palm        (LINDVERNE, LEFT_HAND,  frames(4785, 4834), looks(OWN_FRONT, UP), point(OWN_LEFT, OWN_LEFT, UP), ease(14, 12)));
    done(palm        (LINDVERNE, LEFT_HAND,  frames(4818, 4852), looks(UP, OWN_RIGHT), point(OWN_LEFT, UP), ease(12, 14)));
    done(palm        (LINDVERNE, RIGHT_HAND, frames(4785, 4834), looks(OWN_FRONT, UP), point(OWN_RIGHT, OWN_RIGHT, UP), ease(14, 12)));
    done(palm        (LINDVERNE, RIGHT_HAND, frames(4818, 4852), looks(UP, OWN_LEFT), point(OWN_RIGHT, UP), ease(12, 14)));
    done(fingers     (LINDVERNE, HANDS,      frames(4752, 4806), SOFT49, ease(16, 14)));
    done(fingers     (LINDVERNE, HANDS,      frames(4784, 4852), GLORY49, ease(18, 14)));
    /* The chest answers the hips, the arms go in bows, the hands hang back a little */
    done(counter     (DRACAENE,  parts(CHEST, HEAD, ARMS), frames(4448, 4806), sway(TILT, 0.3, CHEST_TURNS, 1.3), ease(16, 20)));
    done(counter     (ELDREDA,   parts(CHEST, HEAD, ARMS), frames(4452, 4806), sway(TILT, 0.3, CHEST_TURNS, 1.3), ease(20, 20)));
    done(counter     (LINDVERNE, parts(CHEST, HEAD, ARMS), frames(4452, 4806), sway(TILT, 0.3, CHEST_TURNS, 1.3), ease(20, 20)));
    done(curve       (DRACAENE,  ARMS,       frames(4494, 4530), 0.17, ease(10, 10)));
    done(curve       (LINDVERNE, ARMS,       frames(4776, 4836), 0.17, ease(12, 12)));
    done(drag        (DRACAENE,  HANDS,      frames(4500, 4806), 7, ease(12, 12)));
    done(drag        (ELDREDA,   HANDS,      frames(4640, 4806), 9, ease(14, 12)));
    done(drag        (LINDVERNE, HANDS,      frames(4704, 4838), 9, ease(14, 14)));
    /* Eyes */
    done(look        (DRACAENE,  HEAD,       frames(4438, 4600), AUDIENCE, ease(14, 14)));
    done(look        (DRACAENE,  HEAD,       frames(4770, 4812), AUDIENCE, face_beside(LEFT, 26, UP, 5), ease(14, 8)));
    done(look        (ELDREDA,   HEAD,       frames(4494, 4712), AUDIENCE, ease(16, 16)));
    done(look        (ELDREDA,   HEAD,       frames(4712, 4812), AUDIENCE, face_beside(UP, 3), ease(16, 8)));
    done(look        (LINDVERNE, HEAD,       frames(4596, 4700), AUDIENCE, face_beside(UP, 4), ease(16, 14)));
    done(look        (LINDVERNE, HEAD,       frames(4716, 4796), AUDIENCE, ease(14, 12)));
    done(look        (LINDVERNE, HEAD,       frames(4788, 4836), AUDIENCE, face_beside(UP, 28), ease(14, 16)));
    /* The fists open into the offering, and her low arm comes to rest, without a jerk */
    done(steady      (DRACAENE,  ARMS,       frames(4604, 4642), within(0.05, 9), ease(10, 12)));
    /* After the landing of the throw a small way beyond and back; the hips go first, the hand last. */
    done(place       (LINDVERNE, ARMS,       frames(4801, 4817), to(UP, 0.015), ease(5, 10)));
    /* ---- end of bars 49 to 52 ---- */

    /* ---- Post-chorus 1, bars 53 to 56, frames 4806 to 5175 ---- */
    /* Then both stand further to the front, up to the step into the row before Drop 1. */
    done(place       (ELDREDA,   BODY,       frames(4862, 5098), to(RIGHT, 0.03, FRONT, 0.12), ease(50, 40)));
    done(place       (ELDREDA,   BODY,       frames(4862, 4984), to(FRONT, 0.08), ease(44, 40)));
    /* Made together with the chorus she would stand 12 cm off here; so she stands where Drop 1 begins before she lifts the foot. */
    done(place       (ELDREDA,   BODY,       frames(5040, 5172), to(LEFT, 0.12, BACK, 0.11), ease(88, 34)));
    done(place       (LINDVERNE, BODY,       frames(4896, 5102), to(LEFT, 0.1, FRONT, 0.08), ease(60, 44)));
    /* One ease over the whole change of place. */
    done(steady      (dancers(ELDREDA, DRACAENE), HIPS, frames(4862, 4990), within(0.05, 0), level(), ease(16, 16)));
    /* Lindverne's long step to the side ends nearer, or her hips would sink between the feet. */
    /* The free foot is drawn in on its toe, and lifts only behind the other calf; the hips go over the left foot. */
    done(place       (LINDVERNE, HIPS,       frames(4945, 4974), to(BACK, 0.05), ease(13, 14)));
    /* Her chest stays in half profile while the leg glides in. */
    done(turn        (LINDVERNE, CHEST,      frames(4896, 4936), about(UP, 16), ease(12, 16)));
    done(place       (LINDVERNE, HIPS,       frames(4894, 4924), to(UP, 0.05, RIGHT, 0.03), ease(12, 16)));
    done(place       (LINDVERNE, HIPS,       frames(4932, 4982), to(UP, 0.04), ease(18, 18)));
    /* Dracaene's left foot rests on its toes, close behind the right one. */
    done(step        (DRACAENE,  LEFT_LEG,   frames(4797, 4823), frames(4799, 4822), halfway(UP, 0.02)));
    done(place       (DRACAENE,  LEFT_LEG,   frames(4798, 4857), to(LEFT, 0.13, FRONT, 0.02), ease(24, 8)));
    done(roll        (DRACAENE,  LEFT_FOOT,  frames(4797, 4848), over(HEEL_UP, 34), ease(20, 6)));
    done(place       (DRACAENE,  LEFT_LEG,   frames(4880, 4900), to(FRONT, 0.05), ease(9, 9)));
    /* She leads the step into the row: the left foot stands in front, the right one lifts with a bent knee and lands well behind. */
    done(place       (DRACAENE,  BODY,       frames(4886, 5116), to(FRONT, 0.1), ease(50, 40)));
    done(step        (DRACAENE,  RIGHT_LEG,  frames(5055, 5078), frames(5057, 5076), halfway(UP, 0.08, BACK, 0.04)));
    /* The heel lands first. */
    done(roll        (DRACAENE,  LEFT_FOOT,  frames(4880, 4898), over(TOES_UP, 9), ease(7, 7)));
    /* The twist: both heels lift and go out over the balls of the feet. */
    done(step        (ELDREDA,   LEFT_LEG,   frames(5125, 5137), frames(5126, 5136), halfway(UP, 0.015)));
    done(step        (ELDREDA,   LEFT_LEG,   frames(5139, 5151), frames(5140, 5150), halfway(UP, 0.02)));
    done(place       (ELDREDA,   LEFT_LEG,   frames(5125, 5150), to(OWN_LEFT, 0.1), ease(10, 10)));
    done(step        (ELDREDA,   RIGHT_LEG,  frames(5125, 5137), frames(5126, 5136), halfway(UP, 0.015)));
    done(step        (ELDREDA,   RIGHT_LEG,  frames(5142, 5154), frames(5143, 5153), halfway(UP, 0.02)));
    done(place       (ELDREDA,   RIGHT_LEG,  frames(5125, 5153), to(OWN_RIGHT, 0.1), ease(10, 10)));
    done(roll        (ELDREDA,   FEET,       frames(5125, 5151), over(HEEL_UP, 30, TOES_IN, 34), ease(9, 11)));
    done(step        (LINDVERNE, LEFT_LEG,   frames(5125, 5137), frames(5126, 5136), halfway(UP, 0.015)));
    done(step        (LINDVERNE, LEFT_LEG,   frames(5136, 5147), frames(5137, 5146), halfway(UP, 0.02)));
    done(place       (LINDVERNE, LEFT_LEG,   frames(5125, 5146), to(OWN_LEFT, 0.09), ease(10, 9)));
    done(step        (LINDVERNE, RIGHT_LEG,  frames(5125, 5137), frames(5126, 5136), halfway(UP, 0.015)));
    done(step        (LINDVERNE, RIGHT_LEG,  frames(5137, 5148), frames(5138, 5147), halfway(UP, 0.02)));
    done(place       (LINDVERNE, RIGHT_LEG,  frames(5125, 5147), to(OWN_RIGHT, 0.09), ease(10, 9)));
    done(roll        (LINDVERNE, FEET,       frames(5125, 5147), over(HEEL_UP, 30, TOES_IN, 8), ease(9, 10)));
    done(step        (DRACAENE,  LEFT_LEG,   frames(5117, 5129), frames(5118, 5128), halfway(UP, 0.012)));
    done(step        (DRACAENE,  LEFT_LEG,   frames(5138, 5150), frames(5139, 5149), halfway(UP, 0.012)));
    done(place       (DRACAENE,  LEFT_LEG,   frames(5117, 5149), to(OWN_LEFT, 0.075), ease(10, 10)));
    done(step        (DRACAENE,  RIGHT_LEG,  frames(5117, 5129), frames(5118, 5128), halfway(UP, 0.012)));
    done(step        (DRACAENE,  RIGHT_LEG,  frames(5141, 5153), frames(5142, 5152), halfway(UP, 0.012)));
    done(place       (DRACAENE,  RIGHT_LEG,  frames(5117, 5152), to(OWN_RIGHT, 0.075), ease(10, 10)));
    done(roll        (DRACAENE,  FEET,       frames(5119, 5152), over(HEEL_UP, 30, TOES_IN, 6), ease(11, 11)));
    /* The balls of the feet slide close to the floor, they are not lifted off it. */
    done(place       (DRACAENE,  HIPS,       frames(5118, 5146), to(DOWN, 0.035), ease(9, 12)));
    done(turn        (DRACAENE,  LEFT_LEG,   frames(5121, 5150), about(UP, 14), ease(10, 12)));
    done(turn        (DRACAENE,  RIGHT_LEG,  frames(5121, 5150), about(UP, -14), ease(10, 12)));
    done(place       (LINDVERNE, HIPS,       frames(5126, 5148), to(DOWN, 0.022), ease(8, 9)));
    done(turn        (LINDVERNE, LEFT_LEG,   frames(5126, 5148), about(UP, 14), ease(9, 9)));
    done(turn        (LINDVERNE, RIGHT_LEG,  frames(5126, 5148), about(UP, -14), ease(9, 9)));
    done(place       (ELDREDA,   LEGS,       frames(5125, 5137), to(DOWN, 0.075), ease(6, 6)));
    done(place       (LINDVERNE, LEGS,       frames(5126, 5136), to(DOWN, 0.03), ease(5, 5)));
    done(place       (ELDREDA,   LEFT_LEG,   frames(5140, 5150), to(DOWN, 0.032), ease(5, 5)));
    done(place       (ELDREDA,   RIGHT_LEG,  frames(5143, 5153), to(DOWN, 0.032), ease(5, 5)));
    done(place       (LINDVERNE, LEFT_LEG,   frames(5137, 5146), to(DOWN, 0.032), ease(4, 4)));
    done(place       (LINDVERNE, RIGHT_LEG,  frames(5138, 5147), to(DOWN, 0.032), ease(4, 4)));
    /* The weight comes off the feet as the heels go out, so that the knees do not fold. */
    done(place       (DRACAENE,  HIPS,       frames(5119, 5127), to(UP, 0.007), ease(4, 4)));
    done(place       (LINDVERNE, HIPS,       frames(5126, 5133), to(UP, 0.018), ease(3, 4)));
    /* Eldreda steps to the front and not aside. */
    done(place       (ELDREDA,   RIGHT_LEG,  frames(5058, 5135), to(OWN_LEFT, 0.1, OWN_FRONT, 0.15), ease(12, 8)));
    /* Her free foot comes up behind her, and does not swing aside. */
    done(place       (ELDREDA,   LEFT_LEG,   frames(5082, 5114), to(OWN_RIGHT, 0.1, OWN_BACK, 0.08), ease(14, 12)));
    done(place       (ELDREDA,   LEFT_LEG,   frames(5098, 5135), to(OWN_LEFT, 0.01, OWN_FRONT, 0.07), ease(12, 8)));
    done(place       (ELDREDA,   HIPS,       frames(5080, 5137), to(RIGHT, 0.07, FRONT, 0.05), ease(16, 14)));
    /* The kicking foot is not stretched beyond what an ankle can do. */
    done(roll        (LINDVERNE, RIGHT_FOOT, frames(5164, 5175), over(HEEL_UP, 27), ease(4, 4)));
    done(roll        (dancers(ELDREDA, DRACAENE), RIGHT_FOOT, frames(5162, 5175), over(HEEL_UP, 12), ease(6, 6)));
    done(place       (ELDREDA,   LEFT_LEG,   frames(5162, 5174), to(DOWN, 0.066), ease(6, 6)));
    /* The blossom opens high over the head, the face free between the arms. */
    done(turn        (ELDREDA,   ARMS,       frames(5072, 5108), about(LEFT, -14), ease(12, 15)));
    done(place       (ELDREDA,   LEFT_ARM,   frames(5072, 5110), to(OWN_LEFT, 0.04, UP, 0.1), ease(13, 16)));
    done(place       (ELDREDA,   RIGHT_ARM,  frames(5072, 5110), to(OWN_RIGHT, 0.05, UP, 0.1), ease(13, 16)));
    done(turn        (DRACAENE,  ARMS,       frames(5074, 5110), about(LEFT, -26), ease(14, 16)));
    done(place       (DRACAENE,  LEFT_ARM,   frames(5074, 5114), to(OWN_LEFT, 0.085), ease(14, 12)));
    done(place       (DRACAENE,  RIGHT_ARM,  frames(5074, 5114), to(OWN_RIGHT, 0.08), ease(14, 12)));
    done(place       (LINDVERNE, LEFT_ARM,   frames(5074, 5108), to(OWN_LEFT, 0.16, FRONT, 0.1), ease(12, 16)));
    done(place       (LINDVERNE, LEFT_ARM,   frames(5082, 5117), to(OWN_LEFT, 0.06, UP, 0.12), ease(10, 20)));
    done(place       (LINDVERNE, RIGHT_ARM,  frames(5072, 5104), to(OWN_LEFT, 0.05, FRONT, 0.1), ease(14, 18)));
    done(place       (LINDVERNE, RIGHT_ARM,  frames(5082, 5117), to(OWN_RIGHT, 0.08, UP, 0.12), ease(10, 20)));
    /* Under the chin: wrist beside wrist, a fist on each side of the jaw. */
    /* The hands stay under the chin through the dip and go from there to where Drop 1 has them, in one bow up past the cheeks: the clip alone would let them sink to the hips and swing up again. */
    done(take        (ALL,       ARMS,       frames(5144, 5175), done_in(frames(5171, 5175)), ease(8, 3)));
    done(take        (ALL,       parts(CHEST, ARMS), frames(5140, 5172), done_in(frames(5116, 5140)), ease(8, 14)));
    done(place       (ELDREDA,   LEFT_ARM,   frames(5093, 5172), to(OWN_LEFT, 0.045, UP, 0.05, BACK, 0.04), ease(13, 14)));
    done(place       (ELDREDA,   RIGHT_ARM,  frames(5093, 5172), to(OWN_RIGHT, 0.055, UP, 0.05, BACK, 0.04), ease(13, 14)));
    done(place       (DRACAENE,  LEFT_ARM,   frames(5096, 5172), to(OWN_LEFT, 0.04, BACK, 0.045), ease(14, 14)));
    done(place       (DRACAENE,  RIGHT_ARM,  frames(5096, 5172), to(OWN_RIGHT, 0.04, DOWN, 0.01, BACK, 0.045), ease(14, 14)));
    done(place       (LINDVERNE, LEFT_ARM,   frames(5102, 5172), to(OWN_LEFT, 0.07, UP, 0.01, BACK, 0.025), ease(12, 14)));
    done(place       (LINDVERNE, RIGHT_ARM,  frames(5102, 5172), to(OWN_RIGHT, 0.06, BACK, 0.025), ease(12, 14)));
    done(place       (LINDVERNE, LEFT_ARM,   frames(5152, 5175), to(UP, 0.07, OWN_LEFT, 0.12), ease(12, 10)));
    done(place       (dancers(LINDVERNE, DRACAENE), RIGHT_ARM, frames(5158, 5175), to(UP, 0.14), ease(10, 7)));
    done(place       (ELDREDA,   RIGHT_ARM,  frames(5158, 5175), to(UP, 0.11), ease(11, 6)));
    done(place       (ELDREDA,   LEFT_ARM,   frames(5156, 5175), to(UP, 0.09, RIGHT, 0.12), ease(12, 7)));
    done(place       (DRACAENE,  LEFT_ARM,   frames(5156, 5175), to(UP, 0.1, OWN_LEFT, 0.08), ease(12, 7)));
    /* Through the twist the fists ride up under the lifted chins and settle again. */
    done(place       (dancers(ELDREDA, LINDVERNE), ARMS, frames(5122, 5152), to(UP, 0.025, OWN_FRONT, 0.008), ease(13, 14)));
    /* The wings, on the beat of the dancers; Dracaene's arm goes highest and straight. */
    done(earlier     (ELDREDA,   RIGHT_ARM,  frames(4970, 5020), 4, at(frame(4988))));
    done(earlier     (DRACAENE,  RIGHT_ARM,  frames(4970, 5020), 4, at(frame(4988))));
    done(earlier     (LINDVERNE, RIGHT_ARM,  frames(4960, 5026), 3, at(frame(4980))));
    done(earlier     (ELDREDA,   LEFT_ARM,   frames(5016, 5064), 3, at(frame(5032))));
    done(earlier     (LINDVERNE, LEFT_ARM,   frames(4994, 5036), 4, at(frame(5011))));
    done(earlier     (DRACAENE,  LEFT_ARM,   frames(5018, 5066), 4, at(frame(5032))));
    done(turn        (dancers(ELDREDA, LINDVERNE), RIGHT_ARM, frames(4982, 5010), about(FRONT, 16), ease(12, 14)));
    done(turn        (DRACAENE,  RIGHT_ARM,  frames(4978, 5006), about(FRONT, 22), ease(12, 14)));
    done(turn        (dancers(ELDREDA, LINDVERNE), LEFT_ARM, frames(5022, 5050), about(FRONT, -22), ease(12, 14)));
    done(turn        (DRACAENE,  LEFT_ARM,   frames(5020, 5048), about(FRONT, -34), ease(12, 14)));
    /* The high hand goes in front of the brow and the horns, not through them. */
    done(place       (ALL,       RIGHT_ARM,  frames(4972, 5000), to(FRONT, 0.05, UP, 0.04), ease(10, 12)));
    done(place       (ALL,       LEFT_ARM,   frames(5010, 5040), to(FRONT, 0.05, UP, 0.04), ease(10, 12)));
    /* Lindverne's hand reaches across first, and then goes up; Dracaene's left arm is long at the top. */
    done(place       (LINDVERNE, RIGHT_ARM,  frames(4962, 4986), to(OWN_LEFT, 0.13, FRONT, 0.06), ease(11, 8)));
    done(place       (DRACAENE,  LEFT_ARM,   frames(5021, 5046), to(UP, 0.12, OWN_LEFT, 0.04), ease(9, 11)));
    /* Eldreda's hanging arm keeps a hand's breadth from her side. */
    done(place       (ELDREDA,   LEFT_ARM,   frames(4870, 4910), to(OWN_LEFT, 0.03), ease(14, 16)));
    done(place       (ELDREDA,   LEFT_ARM,   frames(4966, 5018), to(OWN_LEFT, 0.06), ease(14, 14)));
    done(place       (ELDREDA,   RIGHT_ARM,  frames(5052, 5070), to(OWN_RIGHT, 0.03), ease(8, 8)));
    /* Dracaene's low hand presses beside her, away from the skirt. */
    done(place       (DRACAENE,  LEFT_ARM,   frames(4806, 4892), to(UP, 0.02, RIGHT, 0.02), ease(14, 20)));
    /* Hands. Low ones press the palm to the floor, fingers flat and out; Eldreda's are half closed while she stands behind. */
    done(fingers     (ELDREDA,   HANDS,      frames(4806, 4890), HALF53, ease(14, 20)));
    done(fingers     (ELDREDA,   RIGHT_HAND, frames(4870, 4990), SOFT53, ease(20, 16)));
    done(fingers     (ELDREDA,   LEFT_HAND,  frames(4870, 5030), SOFT53, ease(20, 16)));
    done(fingers     (DRACAENE,  RIGHT_HAND, frames(4806, 4986), LOW53, ease(14, 14)));
    done(fingers     (DRACAENE,  LEFT_HAND,  frames(4806, 5030), LOW53, ease(14, 16)));
    done(palm        (LINDVERNE, RIGHT_HAND, frames(4888, 4930), looks(BACK, BACK, DOWN), point(DOWN), ease(10, 14)));
    done(fingers     (LINDVERNE, RIGHT_HAND, frames(4868, 4986), LOW53, ease(24, 14)));
    done(fingers     (LINDVERNE, LEFT_HAND,  frames(4868, 5016), LOW53, ease(24, 16)));
    done(bend        (dancers(ELDREDA, DRACAENE), RIGHT_HAND, frames(4806, 4978), wrist(BACK, 60, IN, 10, THUMB, 0), ease(14, 22)));
    done(bend        (LINDVERNE, RIGHT_HAND, frames(4902, 4980), wrist(BACK, 60, IN, 10, THUMB, 0), ease(24, 10)));
    done(bend        (dancers(ELDREDA, DRACAENE), LEFT_HAND, frames(4806, 5024), wrist(BACK, 60, IN, 10, THUMB, 0), ease(14, 10)));
    done(bend        (LINDVERNE, LEFT_HAND,  frames(4886, 5018), wrist(BACK, 60, IN, 10, THUMB, 0), ease(14, 10)));
    /* Dracaene's left hand lies level and presses down. */
    done(palm        (DRACAENE,  LEFT_HAND,  frames(4806, 4876), looks(DOWN), point(RIGHT), ease(6, 18)));
    /* The two wings: folded to the palm as the arm goes over the head, bent back as it presses out and down. */
    done(fingers     (ALL,       RIGHT_HAND, frames(4972, 5080), WING, ease(14, 16)));
    done(fingers     (dancers(ELDREDA, DRACAENE), LEFT_HAND, frames(5014, 5080), WING, ease(14, 16)));
    done(fingers     (LINDVERNE, LEFT_HAND,  frames(5000, 5086), WING, ease(14, 16)));
    done(fingers     (ALL,       RIGHT_HAND, frames(4968, 5008), ROOF53, ease(12, 12)));
    done(fingers     (ALL,       LEFT_HAND,  frames(5010, 5048), ROOF53, ease(10, 12)));
    /* Hands that hang where the dancers' do: the backs to the audience, the fingers down. */
    done(palm        (DRACAENE,  HANDS,      frames(4494, 4524), looks(FRONT), point(UP), ease(11, 12)));
    done(palm        (DRACAENE,  RIGHT_HAND, frames(4766, 4806), looks(BACK, BACK, DOWN), point(DOWN, LEFT), ease(12, 14)));
    done(palm        (DRACAENE,  LEFT_HAND,  frames(4764, 4802), looks(BACK, DOWN), point(DOWN, RIGHT), ease(14, 12)));
    done(palm        (LINDVERNE, RIGHT_HAND, frames(4774, 4792), looks(BACK, DOWN), point(RIGHT, DOWN), ease(8, 10)));
    done(palm        (LINDVERNE, LEFT_HAND,  frames(4774, 4792), looks(BACK, DOWN), point(LEFT, DOWN), ease(8, 10)));
    done(earlier     (LINDVERNE, ARMS,       frames(4774, 4816), 1, at(frame(4792))));
    done(palm        (ELDREDA,   LEFT_HAND,  frames(4884, 4950), looks(DOWN), point(RIGHT), ease(14, 14)));
    done(palm        (DRACAENE,  RIGHT_HAND, frames(4940, 4977), looks(BACK, DOWN), point(DOWN), ease(14, 6)));
    done(palm        (ELDREDA,   LEFT_HAND,  frames(4996, 5020), looks(BACK, BACK, RIGHT), point(DOWN), ease(12, 7)));
    done(palm        (DRACAENE,  LEFT_HAND,  frames(5002, 5022), looks(BACK, LEFT), point(DOWN), ease(9, 7)));
    /* Before each wing and before the blossom the arm sinks and draws back; at the end of the wing it goes a little too far and comes back. */
    done(place       (dancers(ELDREDA, DRACAENE), RIGHT_ARM, frames(4960, 4973), to(DOWN, 0.02, OWN_RIGHT, 0.03, FRONT, 0.01), ease(7, 6)));
    done(place       (LINDVERNE, RIGHT_ARM,  frames(4965, 4978), to(DOWN, 0.03, OWN_RIGHT, 0.02), ease(7, 6)));
    done(place       (dancers(ELDREDA, DRACAENE), LEFT_ARM, frames(5006, 5019), to(DOWN, 0.01, OWN_LEFT, 0.04, FRONT, 0.02), ease(7, 6)));
    done(place       (dancers(LINDVERNE, DRACAENE), ARMS, frames(5060, 5074), to(DOWN, 0.02, FRONT, 0.01), ease(8, 6)));
    done(place       (ELDREDA,   RIGHT_ARM,  frames(5060, 5074), to(DOWN, 0.02, FRONT, 0.02), ease(8, 6)));
    done(place       (DRACAENE,  ARMS,       frames(5083, 5097), to(UP, 0.025), ease(4, 10)));
    /* The high hand, as the dancers': across with the palm to the audience and the thumb hanging, over the head pressing up, and out beside her with the palm outwards. */
    done(palm        (ELDREDA,   RIGHT_HAND, frames(4970, 4993), looks(FRONT), point(RIGHT), ease(8, 9)));
    done(palm        (ELDREDA,   RIGHT_HAND, frames(4981, 5003), looks(UP, UP, FRONT), point(RIGHT), ease(8, 9)));
    done(palm        (ELDREDA,   RIGHT_HAND, frames(4989, 5014), looks(LEFT, LEFT, UP), point(UP, UP, RIGHT), ease(8, 11)));
    done(palm        (DRACAENE,  RIGHT_HAND, frames(4973, 4992), looks(FRONT), point(RIGHT), ease(8, 9)));
    done(palm        (DRACAENE,  RIGHT_HAND, frames(4979, 5001), looks(UP, UP, FRONT), point(RIGHT), ease(8, 9)));
    done(palm        (DRACAENE,  RIGHT_HAND, frames(4987, 5012), looks(LEFT, LEFT, UP), point(UP, UP, RIGHT), ease(8, 11)));
    done(palm        (LINDVERNE, RIGHT_HAND, frames(4975, 4998), looks(FRONT), point(RIGHT), ease(8, 9)));
    done(palm        (LINDVERNE, RIGHT_HAND, frames(4986, 5008), looks(UP, UP, FRONT), point(RIGHT), ease(8, 9)));
    done(palm        (LINDVERNE, RIGHT_HAND, frames(4994, 5019), looks(LEFT, LEFT, UP), point(UP, UP, RIGHT), ease(8, 11)));
    done(bend        (dancers(ELDREDA, DRACAENE), RIGHT_HAND, frames(5003, 5076), wrist(BACK, 62, IN, 8, THUMB, 0), ease(13, 20)));
    done(bend        (LINDVERNE, RIGHT_HAND, frames(5008, 5078), wrist(BACK, 62, IN, 8, THUMB, 0), ease(13, 20)));
    done(palm        (DRACAENE,  LEFT_HAND,  frames(5018, 5037), looks(FRONT), point(LEFT), ease(8, 9)));
    done(palm        (DRACAENE,  LEFT_HAND,  frames(5024, 5046), looks(UP, UP, FRONT), point(LEFT), ease(8, 9)));
    done(palm        (DRACAENE,  LEFT_HAND,  frames(5030, 5051), looks(RIGHT, RIGHT, RIGHT, UP), point(UP, UP, LEFT), ease(10, 11)));
    done(palm        (ELDREDA,   LEFT_HAND,  frames(5015, 5038), looks(FRONT), point(LEFT), ease(8, 9)));
    done(palm        (ELDREDA,   LEFT_HAND,  frames(5023, 5048), looks(UP, UP, UP, FRONT), point(LEFT), ease(9, 9)));
    done(palm        (ELDREDA,   LEFT_HAND,  frames(5031, 5059), looks(RIGHT, RIGHT, RIGHT, UP), point(UP, UP, LEFT), ease(10, 11)));
    done(palm        (LINDVERNE, LEFT_HAND,  frames(4976, 5008), looks(OWN_BACK, OWN_BACK, DOWN), point(DOWN, DOWN, OWN_LEFT), ease(14, 10)));
    done(palm        (LINDVERNE, LEFT_HAND,  frames(5002, 5028), looks(OWN_RIGHT, OWN_FRONT), point(UP), ease(9, 9)));
    done(palm        (LINDVERNE, LEFT_HAND,  frames(5014, 5038), looks(FRONT), point(LEFT, UP), ease(10, 14)));
    done(palm        (LINDVERNE, LEFT_HAND,  frames(5019, 5046), looks(UP, UP, UP, FRONT), point(LEFT), ease(8, 10)));
    done(palm        (LINDVERNE, LEFT_HAND,  frames(5032, 5062), looks(RIGHT, RIGHT, UP), point(UP, LEFT), ease(11, 12)));
    done(bend        (DRACAENE,  LEFT_HAND,  frames(5040, 5076), wrist(BACK, 62, IN, 8, THUMB, 0), ease(13, 18)));
    done(bend        (ELDREDA,   LEFT_HAND,  frames(5043, 5076), wrist(BACK, 62, IN, 8, THUMB, 0), ease(14, 18)));
    /* Lindverne's left hand goes up before the chest with the fingers up. */
    done(bend        (LINDVERNE, LEFT_HAND,  frames(5047, 5078), wrist(BACK, 62, IN, 8, THUMB, 0), ease(14, 16)));
    /* The blossom: palms up and out; then the fingers close and the fists lie on the wrists, bent outwards. */
    done(fingers     (dancers(ELDREDA, DRACAENE), HANDS, frames(5064, 5114), LOW53, ease(16, 16)));
    done(fingers     (LINDVERNE, HANDS,      frames(5066, 5110), FAN, ease(16, 14)));
    /* The closing towards the chin begins with the little finger while the arms still come down. */
    done(fingers     (ALL,       HANDS,      frames(5089, 5118), bent(little_finger(46, 40)), ease(15, 12)));
    done(fingers     (ALL,       HANDS,      frames(5091, 5118), bent(ring_finger(44, 40)), ease(15, 12)));
    /* A chalice: the palms look at each other and up, the fingers go up and out. Dracaene's hands hang back until the arms are nearly up, and then open. */
    done(palm        (ELDREDA,   RIGHT_HAND, frames(5061, 5076), looks(DOWN, OWN_LEFT), point(OWN_RIGHT, DOWN), ease(9, 6)));
    done(bend        (ELDREDA,   RIGHT_HAND, frames(5066, 5090), wrist(BACK, 62), ease(9, 12)));
    done(palm        (ELDREDA,   RIGHT_HAND, frames(5078, 5107), looks(OWN_LEFT, UP), point(UP, OWN_RIGHT), ease(12, 11)));
    done(palm        (ELDREDA,   LEFT_HAND,  frames(5076, 5107), looks(OWN_RIGHT, OWN_RIGHT, OWN_BACK), point(UP, UP, OWN_LEFT), ease(10, 11)));
    done(palm        (DRACAENE,  RIGHT_HAND, frames(5062, 5081), looks(OWN_LEFT, DOWN), point(DOWN, OWN_RIGHT), ease(9, 9)));
    done(palm        (DRACAENE,  LEFT_HAND,  frames(5062, 5081), looks(OWN_RIGHT, DOWN), point(DOWN, OWN_LEFT), ease(9, 9)));
    done(earlier     (DRACAENE,  ARMS,       frames(5066, 5096), 1, at(frame(5080))));
    done(palm        (DRACAENE,  RIGHT_HAND, frames(5075, 5092), looks(OWN_FRONT), point(OWN_RIGHT, UP), ease(9, 8)));
    done(palm        (DRACAENE,  RIGHT_HAND, frames(5083, 5107), looks(OWN_LEFT, UP), point(UP, UP, OWN_RIGHT), ease(9, 10)));
    done(palm        (DRACAENE,  LEFT_HAND,  frames(5075, 5092), looks(OWN_FRONT), point(OWN_LEFT, UP), ease(9, 8)));
    done(palm        (DRACAENE,  LEFT_HAND,  frames(5083, 5107), looks(OWN_RIGHT, UP), point(UP, UP, OWN_LEFT), ease(9, 10)));
    /* Lindverne scoops: the left palm opens to the audience, thumb up, while the right one swings in before the chest, hangs loosely and opens upwards last; both end as a chalice. */
    done(palm        (LINDVERNE, LEFT_HAND,  frames(5072, 5098), looks(OWN_FRONT), point(OWN_LEFT, OWN_LEFT, DOWN), ease(9, 10)));
    done(palm        (LINDVERNE, LEFT_HAND,  frames(5088, 5112), looks(OWN_RIGHT, UP, UP), point(OWN_LEFT, UP), ease(9, 11)));
    done(palm        (LINDVERNE, RIGHT_HAND, frames(5066, 5098), looks(OWN_FRONT, RIGHT), point(DOWN), ease(11, 10)));
    done(palm        (LINDVERNE, RIGHT_HAND, frames(5084, 5104), looks(OWN_FRONT, UP), point(DOWN, OWN_FRONT), ease(8, 8)));
    done(palm        (LINDVERNE, RIGHT_HAND, frames(5088, 5112), looks(OWN_FRONT, UP), point(UP, UP, OWN_RIGHT), ease(8, 10)));
    done(fingers     (dancers(ELDREDA, LINDVERNE), RIGHT_HAND, frames(5100, 5169), CHIN53, ease(14, 14)));
    done(fingers     (DRACAENE,  RIGHT_HAND, frames(5100, 5171), CHIN53, ease(14, 14)));
    done(fingers     (ELDREDA,   LEFT_HAND,  frames(5100, 5171), CHIN53, ease(14, 14)));
    done(fingers     (dancers(LINDVERNE, DRACAENE), LEFT_HAND, frames(5100, 5168), CHIN53, ease(14, 14)));
    /* They unroll from the index finger to the little one. */
    done(fingers     (ALL,       HANDS,      frames(5140, 5173), bent(ring_finger(50, 54)), ease(10, 15)));
    done(fingers     (ALL,       HANDS,      frames(5140, 5174), bent(little_finger(52, 56)), ease(10, 14)));
    done(palm        (ELDREDA,   RIGHT_HAND, frames(5100, 5168), looks(UP, OWN_BACK), point(OWN_RIGHT, OWN_RIGHT, UP), ease(14, 14)));
    done(palm        (LINDVERNE, RIGHT_HAND, frames(5100, 5168), looks(UP, OWN_BACK), point(OWN_RIGHT, OWN_RIGHT, UP), by(0.75), ease(14, 14)));
    done(palm        (DRACAENE,  RIGHT_HAND, frames(5100, 5171), looks(UP, UP, OWN_BACK), point(OWN_RIGHT, UP), by(0.6), ease(14, 14)));
    done(palm        (DRACAENE,  LEFT_HAND,  frames(5100, 5167), looks(UP, UP, OWN_BACK), point(OWN_LEFT, UP), by(0.6), ease(14, 14)));
    done(palm        (ELDREDA,   LEFT_HAND,  frames(5100, 5171), looks(UP, OWN_BACK), point(OWN_LEFT, OWN_LEFT, UP), ease(14, 14)));
    done(palm        (LINDVERNE, LEFT_HAND,  frames(5100, 5168), looks(UP, OWN_BACK), point(OWN_LEFT, OWN_LEFT, UP), by(0.75), ease(14, 14)));
    /* The hands close one finger after another, the little one first, and open the other way round. */
    done(fingers     (LINDVERNE, HANDS,      frames(4826, 4890), bent(little_finger(48, 40)), ease(16, 20)));
    done(fingers     (LINDVERNE, HANDS,      frames(4829, 4888), bent(ring_finger(56, 46)), ease(16, 20)));
    done(fingers     (LINDVERNE, HANDS,      frames(4832, 4886), bent(middle_finger(58, 48)), ease(16, 19)));
    done(fingers     (LINDVERNE, HANDS,      frames(4836, 4884), bent(index_finger(52, 42), thumb(20, 25, 20, 20)), ease(16, 18)));
    done(fingers     (LINDVERNE, HANDS,      frames(4838, 4890), FOLD53, ease(14, 20)));
    done(palm        (LINDVERNE, RIGHT_HAND, frames(4836, 4886), looks(UP, UP, OWN_BACK, OWN_LEFT), point(OWN_RIGHT), ease(18, 16)));
    done(palm        (LINDVERNE, LEFT_HAND,  frames(4836, 4886), looks(UP, UP, OWN_BACK, OWN_RIGHT), point(OWN_LEFT), ease(18, 16)));
    done(place       (LINDVERNE, LEFT_ARM,   frames(4822, 4872), to(OWN_LEFT, 0.06, BACK, 0.02), ease(18, 18)));
    done(place       (LINDVERNE, RIGHT_ARM,  frames(4822, 4872), to(OWN_RIGHT, 0.06, BACK, 0.02), ease(18, 18)));
    done(place       (LINDVERNE, ARMS,       frames(4830, 4882), to(UP, 0.045), ease(16, 24)));
    /* Faces: chins up. The camera of the video stood low, and they look over it to the audience. */
    done(look        (ELDREDA,   HEAD,       frames(4806, 4890), AUDIENCE, face_beside(UP, 6), ease(14, 20)));
    done(look        (ELDREDA,   HEAD,       frames(4878, 4970), AUDIENCE, face_beside(LEFT, 50, UP, 10), ease(20, 24)));
    done(look        (ELDREDA,   HEAD,       frames(4946, 4992), AUDIENCE, ease(24, 10)));
    done(look        (DRACAENE,  HEAD,       frames(4806, 4926), AUDIENCE, face_beside(LEFT, 19, UP, 20), ease(7, 34)));
    done(look        (DRACAENE,  HEAD,       frames(4890, 4990), AUDIENCE, face_beside(UP, 4), ease(30, 10)));
    done(look        (LINDVERNE, HEAD,       frames(4830, 4884), AUDIENCE, face_beside(UP, 4), ease(14, 16)));
    done(look        (LINDVERNE, HEAD,       frames(4866, 4936), AUDIENCE, face_beside(RIGHT, 16, UP, 8), ease(16, 18)));
    done(turn        (LINDVERNE, HEAD,       frames(4872, 4940), about(UP, -17), ease(16, 20)));
    done(turn        (LINDVERNE, HEAD,       frames(4872, 4940), about(LEFT, -20), ease(16, 20)));
    done(look        (LINDVERNE, HEAD,       frames(4918, 4994), AUDIENCE, face_beside(UP, 12), ease(20, 10)));
    /* The great turn of the heads: each by one line, off softly at 4978 and with a long run-out, to where her dancer shows her profile; the chins level, or the fringes hide the faces. */
    done(look        (ELDREDA,   HEAD,       frames(4970, 5026), AUDIENCE, face_beside(LEFT, 50, UP, 10), ease(36, 14)));
    done(look        (LINDVERNE, HEAD,       frames(4972, 5026), AUDIENCE, face_beside(LEFT, 54, UP, 12), ease(30, 14)));
    done(look        (DRACAENE,  HEAD,       frames(4972, 5026), AUDIENCE, face_beside(LEFT, 50, UP, 15), ease(30, 14)));
    done(look        (ALL,       HEAD,       frames(5012, 5174), AUDIENCE, face_beside(UP, 5), ease(14, 14)));
    done(look        (LINDVERNE, HEAD,       frames(5074, 5116), AUDIENCE, face_beside(RIGHT, 26, UP, 24), ease(16, 16)));
    /* The chins go up on the heels, and come down with the knees. */
    done(look        (LINDVERNE, HEAD,       frames(5122, 5168), AUDIENCE, face_beside(UP, 14), ease(16, 24)));
    done(look        (DRACAENE,  HEAD,       frames(5026, 5066), AUDIENCE, face_beside(RIGHT, 20, UP, 5), ease(14, 14)));
    /* The chest answers the hips, the ways of the hands bow, and the hands hang back on them. */
    done(counter     (ALL,       parts(CHEST, HEAD, ARMS), frames(4862, 5072), sway(TILT, 0.4, CHEST_TURNS, 1.4), ease(20, 16)));
    done(curve       (ALL,       ARMS,       frames(4960, 5108), 0.17, ease(12, 12)));
    done(drag        (ALL,       HANDS,      frames(4966, 5076), 9, ease(10, 10)));
    /* On the way up both arms swing past her side, as the dancer's; and the fists reach the cheeks with the dancers'. */
    done(earlier     (ELDREDA,   ARMS,       frames(5060, 5096), 1, at(frame(5076))));
    done(place       (ELDREDA,   ARMS,       frames(5075, 5098), to(LEFT, 0.12, FRONT, 0.02), ease(9, 14)));
    done(place       (ELDREDA,   ARMS,       frames(5074, 5100), to(DOWN, 0.11), ease(13, 13)));
    done(earlier     (ELDREDA,   ARMS,       frames(5088, 5120), 2, at(frame(5104))));
    done(earlier     (ELDREDA,   HANDS,      frames(5088, 5120), 2, at(frame(5104))));
    done(earlier     (DRACAENE,  ARMS,       frames(5088, 5120), 2, at(frame(5104))));
    done(earlier     (DRACAENE,  HANDS,      frames(5088, 5120), 2, at(frame(5104))));
    /* Their fingers bend as the dancers' do, as WiLoR read them from the video; the lines above have the thumbs, and all of the hand where it is not seen. */
    /* Not with a finger at the cheek, nor in the bowl, where one hand hides the other: there the reading curls fingers that are straight. Nor where it has a hand open or curl for a moment */
    /* that did not: Eldreda's left one about 3845 and 3945, Lindverne's at 5158. */
    done(read_fingers(LINDVERNE, HANDS,      frames(2656, 5160), by(0.85), ease(16, 12)));
    done(read_fingers(dancers(ELDREDA, DRACAENE), HANDS, frames(2656, 3516), by(0.85), ease(16, 14)));
    done(fingers     (ALL,       HANDS,      frames(3326, 3438), bent(index_finger(0, 6), middle_finger(3, 8), ring_finger(3, 8), little_finger(-2, 6), spread(22)), by(0.85), ease(18, 14)));
    done(read_fingers(ELDREDA,   RIGHT_HAND, frames(3544, 4108), by(0.85), ease(14, 14)));
    done(read_fingers(ELDREDA,   LEFT_HAND,  frames(3544, 3838), by(0.85), ease(14, 12)));
    done(fingers     (ELDREDA,   LEFT_HAND,  frames(3632, 3776), FIST37, ease(12, 18)));
    done(fingers     (ELDREDA,   LEFT_HAND,  frames(2938, 3038), FIST37, ease(16, 18)));
    done(read_fingers(ELDREDA,   LEFT_HAND,  frames(3850, 3936), by(0.85), ease(12, 12)));
    done(read_fingers(ELDREDA,   LEFT_HAND,  frames(3962, 4108), by(0.85), ease(14, 14)));
    done(read_fingers(DRACAENE,  HANDS,      frames(3544, 4108), by(0.85), ease(14, 14)));
    done(read_fingers(dancers(ELDREDA, DRACAENE), HANDS, frames(4114, 4210), by(0.85), ease(18, 14)));
    done(read_fingers(dancers(ELDREDA, DRACAENE), HANDS, frames(4284, 5175), by(0.85), ease(14, 10)));
    done(fingers     (dancers(LINDVERNE, DRACAENE), RIGHT_HAND, frames(2884, 2938), ELL, ease(9, 9)));
    done(fingers     (ELDREDA,   RIGHT_HAND, frames(2896, 2938), ELL, ease(9, 9)));
    done(fingers     (ELDREDA,   HANDS,      frames(4602, 4668), OFFER49, ease(16, 20)));
    done(fingers     (ELDREDA,   HANDS,      frames(4632, 4696), bent(four_fingers(5, 4), spread(1)), ease(14, 20)));
    done(fingers     (LINDVERNE, LEFT_HAND,  frames(3276, 3316), FIST37, ease(14, 17)));
    done(fingers     (dancers(ELDREDA, DRACAENE), HANDS, frames(3276, 3314), PINCH37, ease(14, 16)));
    /* Folded into one knot at the collarbone, the fingers do not hang. */
    done(fingers     (DRACAENE,  HANDS,      frames(4274, 4400), HELD47, ease(14, 14)));
    done(fingers     (dancers(ELDREDA, DRACAENE), HANDS, frames(4014, 4048), PINCH37, ease(14, 14)));
    done(fingers     (ELDREDA,   RIGHT_HAND, frames(3184, 3224), FLAT, ease(13, 14)));
    done(fingers     (dancers(ELDREDA, DRACAENE), RIGHT_HAND, frames(3206, 3264), SLACK, ease(13, 14)));
    /* While they point the index finger is straight and the others stay folded, from the aim on: below the reading. */
    done(fingers     (dancers(ELDREDA, LINDVERNE), RIGHT_HAND, frames(3028, 3178), ELL, ease(14, 14)));
    done(fingers     (DRACAENE,  RIGHT_HAND, frames(3028, 3170), ELL, ease(14, 14)));
    done(fingers     (ALL,       LEFT_HAND,  frames(3028, 3127), ELL, ease(14, 12)));
    /* Into Drop 1: down into the knees with the fists under the chin, and up out of it in one go, the arms flung open, into the kick of the game's clip. */
    done(place       (ALL,       HIPS,       frames(5143, 5165), to(DOWN, 0.05), ease(13, 8)));
    /* Up out of the dip into Drop 1: both feet press, a small hop off the left one, and only then the right leg folds, in one whip. */
    done(step        (ELDREDA,   LEFT_LEG,   frames(5160, 5173), frames(5161, 5172), halfway(UP, 0.032)));
    done(step        (LINDVERNE, LEFT_LEG,   frames(5161, 5174), frames(5162, 5173), halfway(UP, 0.03)));
    done(place       (ELDREDA,   HIPS,       frames(5155, 5173), to(UP, 0.03), ease(9, 8)));
    done(place       (DRACAENE,  HIPS,       frames(5156, 5175), to(UP, 0.04), ease(9, 9)));
    done(place       (LINDVERNE, HIPS,       frames(5156, 5175), to(UP, 0.07), ease(10, 9)));
    done(step        (DRACAENE,  LEFT_LEG,   frames(5160, 5174), frames(5162, 5173), halfway(UP, 0.035)));
    done(time        (ELDREDA,   RIGHT_LEG,  frames(5150, 5175), seen_in(frames(5165, 5172)), comes_in(frames(5165, 5174))));
    done(time        (DRACAENE,  RIGHT_LEG,  frames(5150, 5175), seen_in(frames(5164, 5172)), comes_in(frames(5163, 5173))));
    done(time        (LINDVERNE, RIGHT_LEG,  frames(5150, 5175), seen_in(frames(5166, 5173)), comes_in(frames(5164, 5174))));
    done(roll        (ALL,       LEFT_FOOT,  frames(5158, 5175), over(HEEL_UP, 26), ease(8, 9)));
    /* ---- end of bars 53 to 56 ---- */
}
