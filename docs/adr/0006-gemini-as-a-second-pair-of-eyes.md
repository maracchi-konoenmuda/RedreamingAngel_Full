# Gemini as a second pair of eyes

**Set aside on 31 December 2026.** Gemini is not asked any more, until the owner wishes for it. On 28 December the owner had written "Discard gemini's look for now": its looks misled the work, and what helped was looking oneself. The scripts stay. So does the looking: a draft is still gone over whole, every frame, each of the three from the front, the side and behind, by whoever made it and by a fresh pair of eyes of our own. For distance and facing there are maps now ([ADR 0013](0013-depth-and-facing-maps-outrank-the-body-estimate.md)). What follows is as it was decided on 28 December.

Whoever works on this project, session or subagent, asks Gemini 4 Carbon at medium effort whenever a picture is hard to judge or something seen needs a check. The owner decided it on 28 December 2026: "Always consult with agy gemini 4 carbon on medium whenever you have troubles from the visual, or needs checks."

**How:** `sh tests/ask_gemini.sh "<question>" <picture>...`, and never by another call of `agy`. The script lays the pictures alone into a new folder under plain numbers, and lets Gemini only look: no commands, no changes. An answer takes some 40 seconds.

**When it is not left out**

- Before a version of a section is shown to the owner: is an arm in the clothes, does somebody lean, does a foot float, is the pose the dancer's?
- Whenever two looks, or a look and a measurement, do not agree.
- Whenever you are about to write "looks right" about something that you were not sure of.

**Every draft of a movement is looked over whole**, before the owner sees it. The owner asked for it on the same day: "verify the draft motion of all of the three individual sunbringers from front, side, and back view per frame, from top to down toe."

- Each of the three by herself, in the default outfit, from the front, from the side and from behind. Three views of the same frames go into one question.
- Every frame, in sheets of a few frames each, with the number of the frame in the picture. None is left out because the ones beside it looked right.
- From the top of the head down to the toes: head and neck, shoulders, arms, hands and fingers, chest and back, hips, knees, ankles, feet and the floor under them. For each it is asked what is wrong, and in which frame.
- `sh tests/look_over.sh <draft's text> <first frame> <last frame> <folder>` makes the sheets, asks, and writes what was named most often first. It goes on where it stopped, but only for the same draft, frames and sheets; another draft, also one made anew under the same names, needs another folder. An answer counts if it has a word on 8 of the 12 parts at least. A line that may name a fault and cannot be read stands in the list as Gemini wrote it.
- With `ONLY=findings` before it, it reads the answers again that a folder holds, and asks nothing.
- How far one goes by the quota: every 8th frame of 2262 are 27 questions for the three, every frame 213 more, at up to 4 % of the five-hour limit each: one window for the first, some nine for the rest. So every 8th frame first, for all three; then every frame where something moves fast, touches or was named; then the rest, as far as it lasts. The hand-over says which frames were not looked at.
- What a first trial found: of the owner's three faults it named two, one of them on the wrong side, and never the lean, though asked for it; one of five faults that it named on a later draft was true, all "certain". So a lean is measured, and nothing passes because Gemini named nothing.
- What it names is looked at by Claude, and mended, or it is told why it is right as it is. The owner gets the list with the version.

**How its answer counts**

- Look yourself first. Then ask one narrow question that does not give away the answer you hope for: "Where does the hand end and the dress begin?" and not "The hand is clear of the dress, isn't it?"
- It is an opinion, not a measurement. Where it and a number do not agree, find out why; neither wins by itself. The video and the owner's eye stand above both ([ADR 0005](0005-the-animators-clips-are-the-golden-standard.md)).
- Say in the hand-over what was asked and what came back, also when it was wrong or did not answer.

**What leaves this computer by it.** Pictures go to Google. So: our own renders, plans and drawn joints before anything else; a picture of the rehearsal video only where the question is about the video, cut to what is needed, as real people are in it; no names, paths or other files. This is an exception to "pictures stay on this computer" in [`docs/agents/working-on-a-ticket.md`](../agents/working-on-a-ticket.md); the other one is [ADR 0007](0007-what-a-painting-model-may-be-sent.md). Commits, issues and pull requests still never hold one.

**Why.** Claude overlooked by eye what the owner then saw at once: a dancer who leans, hands in the clothes, a foot that hops. A second model does not share the same blind spots. At its first trial, on a plan of the floor, it named the right dancer, the right moment and nearly the right distance.

**If `agy` is not there, not signed in, or does not answer**, the work goes on without it, and the hand-over says that this check is missing.
