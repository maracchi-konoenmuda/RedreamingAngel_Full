# Filling hidden movement: the blind test, and when a model has passed it

The trial of #59. A model may fill what the video hides only if it does so better than a plain curve, on moves of Drop 1 that we know and that it was not shown. This page was written before any model had been run. The bench itself, its questions and all results lie in `data/10_research/2026-12-28/filling/`, as they hold the game's clip.

## What is hidden

The 18 moves of Drop 1 that lie wholly in the game's clip (frames 5199 to 5684 of the dance's text), one at a time, for all three dancers, in four ways:

| Way | What is hidden | What is handed out |
|---|---|---|
| one | one move, 0.3 to 1 s | the key poses at both ends |
| one, with a middle | the same | and the pose halfway |
| two | two moves that follow on each other, 16 of them | the key poses at both ends |
| two, with a middle | the same | and the key pose between them |

With each key pose go the three pictures on its far side, a tenth of a second: the curve needs them for its speed, and MotionBricks asks for them. Nothing else of the clip is handed out.

## What is measured

On each dancer's own bones, 60 frames a second, against the clip: hips, both wrists, the balls of both feet.

- **Speed**: the highest within the move, in % of the clip's.
- **Off**: the furthest from where the clip has that part in the same frame.
- **Way**: the furthest from the clip's way, at whatever moment. Only told.
- **Slides**: how far a ball goes while it stands in the clip (slower than 0.15 m/s for 6 frames or more), beyond what the clip's own does.
- **Ends missed**: how far the answer was from the known key poses before the bench put it right. Only told.

## When it has passed

Each of the four ways is judged by itself, against the plain curve that was given the same questions in the same form. The three dance the same clip, so a move has one vote: the middle one of the three dancers. All three have to hold:

1. **Hands**: the mean of both hands' "off" is smaller than the curve's in so many moves that chance would do it in 5 of 100 cases at most: 13 of 18, 12 of 16.
2. **Hips**: their speed is nearer to the clip's than the curve's, as a ratio, in as many moves.
3. **Feet**: the middle slide is at most 1 cm more than the curve's.

A model that gives many versions gets 64 for each question, from seeds 0 to 63. They are sorted by what a video would show, never by the clip, and **the first of them is what is judged**. The middle, the last, and the one nearest to the clip are told too: if only the last named one passes, the sorting is what has to be better, and the model has not passed.

What a video would show is made up: somebody half a metre wide stands before her, 3 m from the video's camera. Joints beside that are seen, each misread by some 3 cm all through a move. The sorting adds up how far a version is from those, and how far a foot slides that is seen to stand.

The settings are those that the makers' documents name, chosen before the first result. They are changed only for a fault that can be seen without knowing the clip, such as missed ends, and that is told. A model that cannot make a stretch so short is asked for its shortest one, which is then squeezed.

**What does not pass is out.** What passes in one way may be tried in the dance only where what is known is like that.

## What came out, on 28 December 2026

**Neither model passed in any way, so neither is used.** In so many moves they were nearer than the plain curve; both numbers have to reach what is needed:

| What was hidden | Needed | Kimodo: hands, hips | MotionBricks: hands, hips |
|---|---|---|---|
| one move | 13 of 18 | 11 and 13 | 5 and 11 |
| one move, a pose halfway known | 13 of 18 | 7 and 9 | takes no such pose |
| two moves | 12 of 16 | 11 and 14 | 10 and 11 |
| two moves, the key pose between them known | 12 of 16 | 10 and 12 | not asked |

- Kimodo makes 64 versions. With two moves hidden the one nearest to the clip would have passed, with 14 and 12, but what a video shows does not find it. A better way of sorting would need a new test with other moves, as these have been seen now.
- A first run of Kimodo with two moves hidden came to 12 and 12. It does not count, as it missed the poses it was given by up to 44 cm.
- While it still seemed to pass, Kimodo was tried at 1:55.7 to 1:57.0 in a copy of the dance. Eldreda's leg went out to the side where the video shows nothing. Nothing of it was kept.

## The two forms

Both are `.npz` files, metres, y up, she faces +z at the first key pose with her hips over the origin, and her left is at +x. Turns are quaternions x, y, z, w in space, against the SOMA figure with its arms held out. Joints are the 30 that both models have.

| Question | |
|---|---|
| `names`, `parents`, `still` | the 30 joints, what each hangs on, and where it is in the figure with its arms held out |
| `rate`, `seconds` | 30 pictures a second; how long the hidden stretch is, from key pose to key pose, which need not be a whole number of pictures |
| `before_places`, `before_turns` | 4 pictures by 30 joints; the last is the key pose |
| `after_places`, `after_turns` | the same; the first is the key pose |
| `middle_places`, `middle_turns`, `middle_seconds` | none or one pose, and when it is |
| `put_back` | x, z and heading on our stage; only for the bench |

| Answer | |
|---|---|
| `hips` | versions by pictures by 3 |
| `turns` | versions by pictures by 30 by 4. The first picture is the one key pose, the last the other, and those between lie evenly in time, however many there are |
| `made_by` | words |

The bench fills in our 60 frames by a smooth curve, puts right softly what is missed at the ends, and takes it back onto each one's own bones.
