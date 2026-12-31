# 6_check: the faults of a section

- **In:** a section, by its number or its name; the dance's text from `dances/`, and that of another dance if it is held against one; from `data/` the files of the three and of their dance, in both outfits and, for whoever has a chest that gives way, in the further one, what was read of the rehearsal video, its camera, and beside that, if it is there, `where-the-feet-point.csv`, a table of where the dancers' feet point; and the depth and facing maps of the video, where the dance's `maps` says that they lie
- **Out:** a list of faults with moment and dancer, and of what could not be looked at, or only what of it is new against the other dance; below them, where ours stands, reaches or faces otherwise than the maps have the dancers; if asked for, single moments held against the video, in a table and in two pictures of each

    build\tools\check.exe <section>|all [--against <dance text>] [--at <frame or time>,...] [--pictures <folder>] [--dance <file>] [--data <folder>]

Without a section it lists them all. A name with a blank in it goes in quotes: `build\tools\check.exe "Verse 1"`. It takes about 5 s for one section and 30 s for all 17 of them, some 2 s more for a section of 25 s where there are maps, and up to twice as long while a game is running. Where chests give way, working that out adds some 4 s, however many sections are asked for. It measures the whole dance each time.

It only names places to look at. Whether something is wrong there, the owner sees in the review room: frames and times are those of its timeline.

## Only what is new

    build\tools\check.exe "Verse 1, second half" --against dances\redreaming-angel --dance <the dance as it is now>

looks the same section over in both dances, and tells in full only what is new. `make.exe` calls it so by itself. A dance that was accepted has faults too, 56 in this section, and what is new is overlooked among them.

- **Known** is a fault if the other dance has one of the same check, the same joint or limb, and the same outfit in frames that touch or lie side by side, and it is no more than a tenth of the limit worse than there. What is made anew comes out a little otherwise, also beside what was changed, and no limit is known to be right to within less. For the room between two, and for arms in another dancer, it is 1 cm: a tenth would be 7 cm in the one and nothing in the other. For how long a fault lasts, there is no margin: one that only lasts longer is known.
- **New** is all else. What got worse says how much it was in the other dance. Jumps are held against each other bone by bone, and the chest arm by arm: so a new one does not hide behind a known one that it is told with. What is new in one outfit alone is told of that one.
- **Gone** is a fault that only the other dance has. Each check says in one line how many are known and how many are gone, and names the first three of these.
- What could not be looked at is told only for the frames in which the other dance could be. If faults of the other dance lie there, they are not said to be gone, but `not to be looked at any more`.
- Both texts have to have the section, and in the same frames.

It ends with 0 if nothing is new, also if known faults are left, 1 if something is, 2 if nothing is but less could be looked at than in the other dance, and 3 as without the word. It takes less than twice as long: frames in which both dances are alike are measured once.

## Single moments against the video

    build\tools\check.exe Intro --at 120,300,0:06.5 --pictures build\intro

After the faults come these moments: frames of the timeline, or minutes and seconds. Without `--at` it takes from each quarter of the section the moment in which most is off, half a second or more apart. Without `--pictures` there is only the table. The table says of each moment where she and her dancer stand on the studio's floor, which way they face, where each foot is, how far they are from each other, who is left, right, in front and behind, and how many pixels each joint is off.

| Picture | What it shows |
|---|---|
| `frame 300, floor from above.png` | the camera is below. Rings are the dancers' feet as they were read, crosses their shoes by the picture alone; where these two are far apart, nobody knows how far back the dancer is. In color: ours |
| `frame 300, over the video.png` | the video, with the dancer's joints in white, and ours as the camera would see her with the dancer's own lengths: her left side orange, her right side blue. Below stands how far each joint is off, and which ones are hidden, so that the reading only guesses them |

ffmpeg takes the picture from the video. These pictures never go into the repo.

In them she is where she stands. The check of the joints moves her to where the dancer stands first, so a place that is wrong is not told a second time there.

## What the maps say

Below the faults of a section stands `No faults, but places to see`: where ours is otherwise than the [depth and facing maps](../../GLOSSARY.md) of the video have the dancer, [ADR 0013](../../docs/adr/0013-depth-and-facing-maps-outrank-the-body-estimate.md). It changes nothing of what the check ends with, and is not told with `--against`. A computer without the maps checks all else, and says that they were not looked at.

    1:24.83 to 1:24.97, frames 5090 to 5098, most in 5094: 22 cm  Dracaene's right wrist too far to the back: 11 before the hips, by the maps 35 before; the body estimate 31 before, near to the maps: it is ours

| What | Told from | Why so much | What looking at places of Chorus 1 and Post-chorus 1 by eye has shown |
|---|---|---|---|
| how far shoulders, elbows, wrists and ankles are before or behind the hips | 12 cm | a joint is known to 4 to 9 cm, the hips to 5 | 23 of 31 held, 2 were mistaken, 6 ankles could not be told |
| where a standing foot points | 20 degrees | 90 of 100 stands are within 18 of what marks in the picture say | 8 of 13 held, 2 were mistaken, 3 could not be told |
| where an open palm looks | 30 degrees | map and hand model are 23 apart in the middle | 1 of 4 held, 3 could not be told; hardly a hand is open, flat and slow enough |
| how chest and hips are turned | 20 degrees | 90 of 100 pictures are within 9 to 22 of the body estimate | the chest had none; none of 6 held at the hips, before which a shirt hangs |
| how far the chest is tipped | 12 degrees | the same: within 5 to 9 | none of 2 could be made sure of |
| how shoulders and hips are tilted aside | 10 degrees | the same: within 3 | there were none; it goes by how high the joints are in the picture, which the maps add little to |

The owner has accepted none of these numbers. Nothing here is a fault until the owner has said what a use is worth.

- Ours is measured on a body as large as the dancer's, `held_against.c`, and may do the same 4 frames earlier or later. What a dancer's clothes make of it all the while is taken off.
- Of five pictures the middle one counts, and it has to be too much in five in a row, or in three for hands, which were read less often. Of a foot a whole second of its stand counts.
- **The body estimate** is told with each place: where it is off as well, the fault was there before; where it is near to the maps, it is ours.
- **Not looked at** is what is hidden, blurred, behind an arm, at an edge, outside of the maps or at the end of their range, a hand that is shut or seen from its edge, and a foot in the air. It is counted with its reason, use by use, and never as good.
- **What the owner asked for** otherwise than the video stands in `the_dance.c`, as `owner_asked(ALL, BODY, frames(5120, 5175), "the way into Drop 1")`: who, which part and when as in a wish, then what was asked. A dance that is a text has a line `owner-asked 5120-5175 all body the way into Drop 1` for it. Places in it are told apart, with that line.
- The hips' tilt to the front is not looked at: no joint tells it. Nor does the surface of clothes tell how a body is turned: a shirt follows a quarter to two thirds of a turn.

## What it says

| Word | What it means |
|---|---|
| `2 FAULTS` | so many places are beyond the limit, each with how much, who, which outfit, and when |
| `ok` | everything was looked at, and nothing is beyond the limit. Below it stands what comes nearest |
| `too short to count` | beyond the limit, but for less than the frames that count; it is told, and is no fault |
| `NOT ALL SEEN` | nothing is beyond the limit, but some of it could not be looked at |
| `NOT MEASURED` | nothing of it could be looked at |

What could not be looked at stands below each check with its reason, also where there are faults. A fault that lies across the border of two sections is told whole in both, also where one reading ends there and the next begins: readings without a gap between them are gone over as one, as far as they are opened for the section, which is those that come within 2 s of it.

It ends with 0 if everything was looked at and nothing is wrong, 1 if there are faults, 2 if there are none but not everything could be looked at, and 3 if it could not begin, or could not show a moment or a picture that was asked for; then there may be faults as well, and they are listed.

## What it looks for

| What | Limit | Why so much | Accepted by the owner |
|---|---|---|---|
| **Arms in clothes or body**, from the elbow on | 3 cm | as deep as in the game's own clips | yes |
| the same, for how long | 3 frames | what is shorter is hardly seen | not yet |
| **Arms deeper in a chest than it can give way**, of whoever has a line `chest-gives` | 3 mm, for 3 frames | less is a crease where skin meets skin | not yet; how the chest gives way is |
| **Soles in the floor**, the whole sole | 1 cm | as deep as the tips of the toes in the game's own clips | yes |
| **Steps missing**: a foot goes along the floor from one spot to the next | 70 % of the way | in the game's own dance the front of a foot does for 69 % | not yet |
| **Skating**: a planted foot slides while the dancer's is planted too | 10 cm further than theirs | 24 cm where the owner saw one slide; what was good stayed below 5 | yes |
| **Heads that sway** while both feet stand | 1.5 cm more than the dancer's within a second | tells the one try in which heads swayed from all others | yes |
| **Feet bent** on the shin, all ways together, from how she was built | 60 degrees | the game's animators go to 41 in the two drops, once to 55; 110 in Pre-chorus 1 was what the owner saw as impossible for bones | not yet |
| **Shoulders that stay down** under a raised arm | 16 degrees lower than the game's animators have them | 17 to 21 where the owner missed them | yes |
| **Room between two of them**, from hips to hips | 70 cm | below it an elbow had to give way | yes |
| **Arms in another dancer**: trunk, legs and arms, for 3 frames | 0 cm | there is none in the rough cut; where they hold hands it does not look | not yet |
| **Jumps**: a bone turns faster, slower or another way from one frame to the next | 50 degrees | about the most in what the owner had found good | yes, for hair and cloth |
| **Jumps**: a bone goes faster, slower or another way from one frame to the next | 5 cm | 3.3 at most in the rough cut, in a leap | not yet |
| **Jumps of feet** on the stage: a foot goes faster, slower or another way from one frame to the next | 5 cm | 4.9 at most in the rough cut; the feet that were seen to leap in the Intro and Verse 1 of 28 December 2026 come to 5.7, 10.4 and 10.9 | not yet |
| **Places**: standing elsewhere than the dancer | 10 cm | 7 at most to the side in the Intro of 28 December 2026, whose places are right | not yet |
| **Facing**: hips that face another way | 15 degrees | 5 at most in that Intro | not yet |
| **Sides**: left, right, in front or behind another one, and the dancers the other way round | 10 cm, both | two nearly one behind another change sides by a sway | not yet |
| **Legs**: the wrong one in front, or crossed, while the dancer's are not | 5 cm, both | what the search for the wrong legs of Pre-chorus 1 went by | not yet |
| **Stance**: feet that stand to each other otherwise, on legs as long as the dancer's | 15 cm | 11 of the 15 sections that go by the video stay below 11 in 95 of 100 frames, one comes to 14, and three where stances are wrong to 39 and more | not yet |
| **Steps shorter than the dancer's**, of theirs that go 15 cm or further | 75 % of the way | those of that Intro that are seen to be too short go 48 to 62 % | not yet |
| **Joints** far from where the picture has the dancer's: head, wrists, hips, knees, ankles | 15 cm | the wrists of that Intro are mostly 10 off | not yet |
| **Knees, elbows and ankles that bend to and fro** where the dancer's do not, within 0.4 s | 12 degrees more | Dracaene's knee of the owner's recording had 13 to 20, Lindverne's raised leg 30 to 43 | not yet |
| **Head and hands that go to and fro** where the dancer's do not, within 0.4 s | 5 cm more | a hand that crept on after the dancer's had stopped had 7; none in the accepted Pre-chorus 1 has 5 | not yet |
| **Hips that brake** and set off again where the dancer's go on, aside, within 0.4 s | 15 cm/s more | 27 to 45 where the owner called a way "not smooth"; 14 at most since then | not yet |
| **The knee she stands on**, bent otherwise than the dancer's | 20 degrees | less than 21 in 95 of 100 frames of the accepted sections; 33 where Eldreda crouched | not yet |
| **Hips higher or lower** over the lower foot, on a body like the dancer's | 8 cm | less than 6 in 95 of 100 frames; 9 where Eldreda crouched | not yet |
| **Hips and chest elsewhere** over the feet, on a body like the dancer's | 11 cm | 12 to 16 before the landings were mended, 11 at most since then | not yet |
| **Legs further apart** than the dancer's, knees and feet, as the camera sees them | 4 % of a leg | the owner saw 5 | not yet |
| **Hips that go up and down less** on the beat than the dancer's, for two beats or more | 60 % as far | 22 to 54 where the owner missed the bounce, 63 and more once it was mended | not yet |
| **Hops** and leaps that only the dancer makes, or only she | 40 % as high as the other's | 28 at most where the owner saw a foot nailed to the floor, 43 and more once it was mended | not yet |
| **Feet that point elsewhere** than the dancer's while theirs stand, where marks in the picture say how | 20 degrees | the owner saw feet that point to the front where the dancer's point to the side; 19 of 165 stands of that dance were beyond it, up to 40, and 10 is the most where they were mended. The table is right to 5 to 10 | not yet |
| the same, where it was told by eye | 25 degrees | two people who measured the same dance were up to 24 apart in 90 of 100 stands; 10 of 108 stands of that dance were beyond it, up to 36, and 15 is the most since then | not yet |
| **Faces** turned another way than the dancer's | 20 degrees | less than that in 95 of 100 frames; Eldreda's was 77 off | not yet |
| **Eyes that stay aside** in the head, for half a second or more | 6.5 degrees | 7 is as far as `look.c` lets them go; the game's animators hold 6.1 in Drop 1 | not yet |
| **Chins too high**: a head tipped back, for 6 frames or more | 34 degrees | the owner saw Lindverne's head tipped back so far that her smile looked like a sneer, at 38 and more; 31 at most in the accepted sections before that, and 27 in Drop 1 | not yet |
| **Hands that open or close quicker** than the game's animators have them, by 60 degrees or more, while the arm carries them less than 15 cm | 5.5 frames | 6.5 is the quickest in the two drops | not yet |

A chest that gives way makes room for an arm as far as it can. What is still in her then no softness helps: the arm has to move. [`soft_chest.c`](../shared/README.md) works out both, so what is looked at is what the review room draws. Here the further outfit is looked at too. Of each frame only the deepest arm is known, so a stretch is told of the dancer, with the arm that is deepest in it, in which frame and by which bone; `the other too` says that in some of its frames the other arm is deeper. If nobody has a line `chest-gives`, nothing is said of it. In the two drops it is looked at as well, as arms in clothes are.

The same spot is never told twice: arms in clothes are looked for round the hips, up to 15 to 17 cm above them, and the chest that gives way begins 17 to 21 cm above them; no drawn point belongs to both. But one arm can be in her clothes with the hand and in her chest higher up, and then each is told.

The first two kinds of jump go by the bones, each as the one that it hangs on sees it. A leg that turns by a few degrees takes its foot 10 cm along, and no bone says so: hence the third, which goes by where ankle and ball of the foot are on the stage.

Those from places to joints are held against the video, in the studio's metres, and what lasts less than 6 frames is left out. How far away from the camera a dancer stands, the reading knows badly. The shoes in the picture say it a second time. Only what is wrong by both, and by 8 cm beyond, counts, and the fault says how sure it is. So one who is 20 cm aside is always found; to the front or back it takes about 20 to 25. A step is looked at from one stand of the dancer's foot to the next; where the picture does not show one of the two, that step is said to be not looked at. Drop 1 and Drop 2 are the game's own dance, not that of the video: they are left out, and it is said.

The twelve after them, not counting where feet point and chins, tell what a person sees at once and no place does: a knee that trembles is where it should be in every frame. The first three count what she does beyond the dancer, less the most that the dancer does within 4 frames: so an accent of theirs is never held against her, nor one that comes a little early. Knee, height, balance, legs and faces have to last a fifth of a second. A knee that is bent only in depth, where the picture shows the dancer's three joints, is no fault, as nobody sees it from the front and depth is read worst. Knees and feet are measured on her own body, as the owner sees that, and only further apart is a fault. Eyes are not read from the video: only hers are looked at.

Bounce and hops are both held against the dancer on a body as large as theirs. The bounce is what is left of the height of the hips without their slow way, as a mean over some two beats: it is looked at only where the dancer's go up and down by some 6 cm or more, and more than theirs is no fault. A hop is one if the lower foot goes up by 2.5 cm and comes down again within 0.4 s and the hips go with it by 5.5; from both feet at once it takes 7 cm, as less than that is how the reading has shoes when the dancers bounce. It may come a tenth of a second before or after the dancer's.

Where feet point no reading knows either: it pulls those that are turned out back to the front by 15 to 40 degrees. So it was measured in the picture, stand by stand, and written into a table, whose columns [`foot_table.h`](foot_table.h) describes. Without that table, or where it has nothing of a section, nothing is said of it. A foot points where its sole does, not from its ankle to its toes, as that flips on tiptoe. What counts is where it points over the whole stand; in the air it is not looked at.

No reading knows fingers, so hands are held against the game's own dance, and in the drops they are looked at too. What counts is how long a hand takes for the quickest four fifths of its way, in the mean of its four fingers; a single finger is not told. This one tells right from wrong less surely than the others: at 6 frames instead of 5.5 it would name 9 more in the sections that the owner has accepted.

Each of the twelve, and those of feet that point elsewhere and of chins, names the lines `change` of the dance's text that move her there, those first that begin or end in these frames: `moved by line 989, 930, 1000, 1001 and 1 more`. `no line moves it` says that it came with the reading or from a program after it.

But for bounce, hops, hands, where feet point, and chins, which were chosen on Build 1 to Post-chorus 1, they were chosen on Pre-chorus 1 and the lunge of Verse 1, as these were before the owner named a fault and after it was mended: each names the one and not the other. The accepted sections still have some; `--against` leaves those out. From the Intro to Pre-chorus 1 that is one stretch with too little bounce, five hops that she does not make, and six hands.

In each of the two drops, which are the game's own dance, five soles and two steps are named for a heel that goes a little into the floor or along it. Nothing is wrong there.

Every dancer, both arms, both feet, every pair of dancers and every pair of their arms are looked at, in both outfits. Only for a chest that gives way there is the further outfit too.

Skating, heads that sway and steps are held against the dancer in the video. So the first two are looked at only where the dance goes by a reading; where the dancer is hidden behind another, nothing can be said. A step along the floor is no fault if the dancer draws that foot in along the floor as well. Which stretches go by which reading, an earlier one or one that [`1_read`](../1_read/README.md) made, and where they hold hands, stands in the dance's text.

What a fault is measured by, and when it is looked for at all, hangs on some smaller numbers. They were carried over from the earlier check with the limits, but for three that are new: the whole sole instead of the tips of the toes, the shoulder's 0.3 s instead of the whole time that the arm is up, and the moment of a slide instead of all the time that the foot stands. The owner has not been asked about any of them:

| Of | What counts | Where it stands |
|---|---|---|
| arms in clothes | how deep 97 % of the points of an arm are at most, so that a finger's tip in a fold is nothing | `src/shared/clothes.c` |
| soles | what lies within 4.5 cm above the lowest point of the shoe as she was built | `src/shared/skin.c` |
| steps | a foot steps if it goes 15 cm or further, faster than 0.35 m/s; it goes along the floor where its sole is less than 4 mm above it; the dancer draws theirs in if their ankle rises less than 2 cm | `by_video.c` |
| skating | the dancer's foot is planted once it is slower than 0.26 m/s, until it is faster than 0.48, for a tenth of a second or more; hers if its sole is less than 3 cm above the floor. The moment that is told holds nine tenths of the slide | the dancer's in `reading.c`, hers in `by_video.c` |
| heads that sway | both feet stand for 0.4 s or more: the dancer's as above, hers with the soles less than 1 cm above the floor and slower than 0.2 m/s | `by_video.c` |
| shoulders | an arm is raised from 80 degrees on, for 0.3 s or more, as a shoulder may come a little after it; what counts is the middle of 0.3 s round each frame | `by_herself.c` |
| arms in another | a trunk is taken for 17 cm thick round its middle line, a leg for 12, an arm for 6 | `limits.h` |
| jumps | those of one dancer with a quarter of a second or less between them are told as one, by the worst bone | `limits.h` |
| hidden | less than 45 % of the dancer's outline is left, of the most within a second | `src/shared/seen.c` |

The limits themselves stand in `limits.h`, each with its name.

## What it does not see

- arms in the chest of a dancer without a line `chest-gives`, and capes, ribbons or hair in anything: but for a chest that gives way, only skirt, hips and thighs are looked at, round the hips
- an arm further than 5 cm behind the ribs of a chest that gives way: from there on nothing is told of it
- what is not drawn, as a cape that a dancer `takes-off`: neither whether an arm is in it nor how its bones jump
- a foot that hangs a little over the floor while the dancer's is planted
- how the camera moved, if there is no `camera-moves.txt` beside the studio's camera: then it takes it as still, which is up to 8 pixels wrong in the Intro, and says so
- how a hand is turned, and which fingers are out: of these only how quickly a hand opens or closes is looked at, and never against the dancer
- whether the dancer lifts their chin as high as she does, as the reading has a lifted one almost level: only hers is looked at; and what the face does
- two dancers in different outfits: each pair is looked at with both in the default outfit, and with both in Moonlit

| File | What it does |
|---|---|
| `check.c` | takes the section, runs all checks and says how it ended |
| `compared.c` | holds what a check found against what it found in the other dance, and says what is new |
| `checks.c` | the list of all checks |
| `limits.h` | every limit, and why it is that much |
| `by_herself.c` | arms in clothes and in a chest that gives way, soles, bent feet, eyes that stay aside, chins that are too high, shoulders, and jumps of bones and feet |
| `by_two.c` | room between two, and arms in another dancer |
| `by_video.c` | steps, skating, heads that sway |
| `by_place.c` | places, facing, sides, legs, stance, short steps, and joints, against the video |
| `by_steadiness.c` | joints that bend to and fro, head and hands that go to and fro, and hips that brake, against the video |
| `by_bearing.c` | the knee she stands on, how high her hips are, whether she is over her feet, how far apart her legs are, and which way her face looks, against the video |
| `by_bounce.c` | how far her hips go up and down on the beat, against the video |
| `by_hops.c` | hops and leaps that only one of both makes, she or the dancer |
| `by_feet.c` | where a foot points while the dancer's stands, against the table |
| `foot_table.c` | reads that table |
| `by_hands.c` | how quickly a hand opens or closes that no arm carries |
| `all_held.c` | one of the three against her dancer in all frames of a stretch |
| `moved_by.c` | which lines of the dance's text move a part of her in some frames |
| `stretches.c` | which stretches of a section go by the video, and by which reading each of their frames does |
| `held_against.c` | one of the three against her dancer in one frame, both in the studio, and how sure it is |
| `stands.c` | how high ball and ankle of a foot are while it stands |
| `laid.c` | lays a reading on the studio's floor, and says what of it the picture shows |
| `moments.c` | chooses single moments, and says their table |
| `shown.c` | the two pictures of a moment |
| `found.c` | gathers what a check found and what it could not look at, and says it |
| `scene.c` | opens and measures the dancers |
| `scene_ask.c` | what the checks ask of these: the readings a section needs, and what was measured of whom |
| `body.c` | opens a dancer in one outfit and finds her joints |
| `measure.c` | goes over the whole dance on all cores: where her joints are, how high her soles, where her feet point, how far her hands are closed, how deep her arms are in clothes |
| `face.c` | which way a face looks, how far it is tipped back, and how far its eyes are aside in it |
| `alike.c` | in which frames two dances are alike, so that these are measured once |
| `in_chest.c` | how deep an arm is still in a chest that has given way, in every frame |
| `maps_told.c` | holds ours against the maps, use by use |
| `on_maps.c` | asks the maps where a dancer's joints, shoes and palms are, or why they cannot tell it |
| `covered.c` | whether somebody's body may be before a spot of the video |
| `differs.c` | finds the stretches in which ours is too far off the maps, and tells them |
| `reading.c` | makes the readings of a dancer ready: her head, her feet, and where she is hidden |

Where bones are at a moment is worked out by `pose.c` of [`src/shared/`](../shared/README.md), as in the review room. From there come too how deep an arm is in clothes (`clothes.c`), what the AI models saw (`seen.c`), the points of her skin, the studio's camera, and the small work on rows of numbers.
