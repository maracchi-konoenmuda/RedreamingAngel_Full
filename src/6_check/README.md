# 6_check: the faults of a section

- **In:** a section, by its number or its name; the dance's text file from `dances/`; from `data/` the files of the three and of their dance, in both outfits, what was read of the rehearsal video, and its camera
- **Out:** a list of faults with moment and dancer, and of what could not be looked at

    build\check.exe <section>|all [--dance <file>] [--data <folder>]

Without a section it lists them all. A name with a blank in it goes in quotes: `build\check.exe "Verse 1"`. It takes about 3 s for one section and 12 s for all 17 of them, and up to twice as long while a game is running. It measures the whole dance each time.

It only names places to look at. Whether something is wrong there, the owner sees in the review room: frames and times are those of its timeline.

## What it says

| Word | What it means |
|---|---|
| `2 FAULTS` | so many places are beyond the limit, each with how much, who, which outfit, and when |
| `ok` | everything was looked at, and nothing is beyond the limit. Below it stands what comes nearest |
| `too short to count` | beyond the limit, but for less than the frames that count; it is told, and is no fault |
| `NOT ALL SEEN` | nothing is beyond the limit, but some of it could not be looked at |
| `NOT MEASURED` | nothing of it could be looked at |

What could not be looked at stands below each check with its reason, also where there are faults. A fault that lies across the border of two sections is told whole in both.

It ends with 0 if everything was looked at and nothing is wrong, 1 if there are faults, 2 if there are none but not everything could be looked at, and 3 if it could not begin.

## What it looks for

| What | Limit | Why so much | Accepted by the owner |
|---|---|---|---|
| **Arms in clothes or body**, from the elbow on | 3 cm | as deep as in the game's own clips | yes |
| the same, for how long | 3 frames | what is shorter is hardly seen | not yet |
| **Soles in the floor**, the whole sole | 1 cm | as deep as the tips of the toes in the game's own clips | yes |
| **Steps missing**: a foot goes along the floor from one spot to the next | 70 % of the way | in the game's own dance the front of a foot does for 69 % | not yet |
| **Skating**: a planted foot slides while the dancer's is planted too | 10 cm further than theirs | 24 cm where the owner saw one slide; what was good stayed below 5 | yes |
| **Heads that sway** while both feet stand | 1.5 cm more than the dancer's within a second | tells the one try in which heads swayed from all others | yes |
| **Shoulders that stay down** under a raised arm | 16 degrees lower than the game's animators have them | 17 to 21 where the owner missed them | yes |
| **Room between two of them**, from hips to hips | 70 cm | below it an elbow had to give way | yes |
| **Arms in another dancer**: trunk, legs and arms, for 3 frames | 0 cm | there is none in the rough cut; where they hold hands it does not look | not yet |
| **Jumps**: a bone turns faster, slower or another way from one frame to the next | 50 degrees | about the most in what the owner had found good | yes, for hair and cloth |
| **Jumps**: a bone goes faster, slower or another way from one frame to the next | 5 cm | 3.3 at most in the rough cut, in a leap | not yet |

In each of the two drops, which are the game's own dance, five soles and two steps are named for a heel that goes a little into the floor or along it. Nothing is wrong there.

Every dancer, both arms, both feet, every pair of dancers and every pair of their arms are looked at, in both outfits.

Skating, heads that sway and steps are held against the dancer in the video. So the first two are looked at only where the dance goes by a reading; where the dancer is hidden behind another, nothing can be said. A step along the floor is no fault if the dancer draws that foot in along the floor as well. Which stretches go by which reading, and where they hold hands, stands in the dance's text.

What a fault is measured by, and when it is looked for at all, hangs on some smaller numbers. They were carried over from the earlier check with the limits, but for three that are new: the whole sole instead of the tips of the toes, the shoulder's 0.3 s instead of the whole time that the arm is up, and the moment of a slide instead of all the time that the foot stands. The owner has not been asked about any of them:

| Of | What counts | Where it stands |
|---|---|---|
| arms in clothes | how deep 97 % of the points of an arm are at most, so that a finger's tip in a fold is nothing | `measure.c` |
| soles | what lies within 4.5 cm above the lowest point of the shoe as she was built | `measure.c` |
| steps | a foot steps if it goes 15 cm or further, faster than 0.35 m/s; it goes along the floor where its sole is less than 4 mm above it; the dancer draws theirs in if their ankle rises less than 2 cm | `by_video.c` |
| skating | the dancer's foot is planted once it is slower than 0.26 m/s, until it is faster than 0.48, for a tenth of a second or more; hers if its sole is less than 3 cm above the floor. The moment that is told holds nine tenths of the slide | `by_video.c` |
| heads that sway | both feet stand for 0.4 s or more: the dancer's as above, hers with the soles less than 1 cm above the floor and slower than 0.2 m/s | `by_video.c` |
| shoulders | an arm is raised from 80 degrees on, for 0.3 s or more, as a shoulder may come a little after it; what counts is the middle of 0.3 s round each frame | `by_herself.c` |
| arms in another | a trunk is taken for 17 cm thick round its middle line, a leg for 12, an arm for 6 | `limits.h` |
| jumps | those of one dancer with a quarter of a second or less between them are told as one, by the worst bone | `limits.h` |
| hidden | less than 45 % of the dancer's outline is left, of the most within a second | `reading.c` |

The limits themselves stand in `limits.h`, each with its name.

## What it does not see

- arms in the chest, and capes, ribbons or hair in anything: only skirt, hips and thighs are looked at round the hips
- a foot that hangs a little over the floor while the dancer's is planted
- whether the movement is the dancer's: only feet and heads are held against them
- faces
- two dancers in different outfits: each pair is looked at with both in the default outfit, and with both in Moonlit

| File | What it does |
|---|---|
| `check.c` | takes the section, runs all checks and says how it ended |
| `checks.c` | the list of all checks |
| `limits.h` | every limit, and why it is that much |
| `by_herself.c` | arms in clothes, soles, shoulders and jumps |
| `by_two.c` | room between two, and arms in another dancer |
| `by_video.c` | steps, skating, heads that sway |
| `found.c` | gathers what a check found and what it could not look at, and says it |
| `scene.c` | opens and measures the dancers, and opens the readings a section needs |
| `body.c` | opens a dancer in one outfit and finds her joints |
| `measure.c` | goes over the whole dance on all cores: where her joints are, how high her soles, how deep her arms are in clothes |
| `skin.c` | chooses points of her skin or clothes, and tells where they are in a pose |
| `clothes.c` | how far out clothes and body are round her hips, and how deep a point is in them |
| `reading.c` | makes the readings of a dancer ready: her head, her feet, and where she is hidden |
| `studio.c` | the camera of the rehearsal video, and where on the studio's floor a spot of its picture is |
| `npz.c`, `inflate.c` | read the files of numbers in which the readings are stored |
| `even.c` | takes the shaking out of a row of numbers, and does other small work on rows |
| `memory.c` | gives memory, and stops the program if there is none |

Where bones are at a moment is worked out by [`src/shared/pose.c`](../shared/README.md), as in the review room.
