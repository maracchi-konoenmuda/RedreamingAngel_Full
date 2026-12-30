# 2_change: a move, changed as somebody wishes

- **In:** the name of a section; a dance's text file with lines `change`; from `data/` what it names: the three in both outfits, with their clips, and their dances
- **Out:** in `data/8_carried_over/<section>, changed/` the whole dance with these changes in it, and a dance's text that says which they are and by which the review room shows it

      build\change.exe [--also-accepted] [--frames <first>-<last>] [--into <folder>] [--data <folder>] [--dance <file>] "Build 1"

It takes about 2 s for a section. What was changed may put an arm into a skirt, and hair and clothes do not know of it yet. So its place is after carrying over, and all that follows adapts by itself:

    carry  ->  change  ->  weigh  ->  clear --chest  ->  swing  ->  clear  ->  join  ->  press

[`build\make.exe`](../8_make/README.md) does all of them by one command.

It also works on the dance as it is.

| Option | What it changes |
|---|---|
| `--frames 2592-2960` | these frames of the timeline instead of the section's |
| `--also-accepted` | changes and takes back what is accepted too. Without it a change that touches an accepted frame is refused, and so is one that was accepted meanwhile and would be taken out. Of a section that is `way-out-open` only the frames of its lines `reading` are open |
| `--into <folder>` | another folder for what comes out. One that is there already is refused: nothing is written over |

## The lines

A wish is a line in the dance's text, before the first dancer:

    change  <when>  <who>  <part>  <kind and how much>  [about ...]  [by ...]  [comes ...]  [goes ...]

    change  2640-2800  Eldreda  body  turn 15

| | What may stand there |
|---|---|
| when | frames of the timeline: `2640-2800`; bars and beats, also tenths of a beat: `29.3-31.1.5`; or a written move in quotes: `"Step to the side"` |
| who | a name, some with commas and no blank between them, or `all` |
| part | `body`, `hips`, `chest`, `head`, `left-arm`, `right-arm`, `arms`, `left-hand`, `right-hand`, `hands`, `left-leg`, `right-leg`, `legs`, `left-foot`, `right-foot`, `feet`, or some with commas between them. An arm is always meant with its hand, and a leg with its foot; a hand alone is turned at the wrist, or shaped, while its arm goes on as before, and a foot alone is only for `roll` |
| `about` | which pose a change goes by: a frame; `key`, the key pose of the move; `before`, the key pose before it. For `size`, `steps`, `mirror`, and `turn` of the whole body; with any other kind it is refused |
| `by` | so much of it: `0` is none, `0.5` half, `1` all, up to `3` |
| `comes`, `goes` | in how many frames it comes and goes, if not as usual |

| Kind | What it does | As in |
|---|---|---|
| `later`, `earlier` | a key pose comes so many frames later or earlier; on frames, those after `at`, or bars and beats. For a part alone it begins later than the others: overlap | `later 6` · `later 6 at 2703` |
| `moving-hold` | that of a written move is so many frames longer; below 0 shorter | `moving-hold 12` |
| `time` | what was seen in some frames is seen in others: a tsume shorter or longer. Bars and beats do too: `time 29.3-29.4 to 29.3.2-29.4` | `time 2695-2711 to 2698-2708` |
| `place` | elsewhere, by metres: `left` `right` `front` `back` of the stage as the audience sees it, `up` `down`, `own-left` ... as she faces, `along` her path or `beside` it. `hips place down` sinks her over feet that stay; with an arm or a leg its hand or foot moves | `place left 0.1 down 0.03` |
| `turn` | turned further, in degrees, about `up` (to the audience's left; below 0 to its right), `left` or `front` of the stage, or `own-up` ..., which go with her while she turns round, but on a key pose are those of that pose; or `turn audience`. A hand alone has words of its own too: `back` or `palm`, `thumb` or `little`, `in` or `out`, as for `bend`. `about` a frame turns her path round where she is then | `turn 15` · `turn 10 own-front` · for a hand `turn 20 back` |
| `bend` | a hand is bent so far on its forearm, in degrees, whatever it did before: `back` or towards the `palm`, to the `thumb` or to the `little` finger, twisted `in` as a palm turns down or `out` as it turns up. 0 is straight on, with the thumb up if the forearm points ahead. What is not said goes on as before, and with `by 0.8` a fifth of what it did stays alive in it | `bend back 65` · `bend palm 20 thumb 10 in 30` |
| `palm` | a hand is held so that its palm looks one way and its fingers point another, on the stage or as she faces, while the arm goes on moving under it. A `+` says what lies between two ways, and a way that is said twice counts twice | `palm up fingers own-back` · `palm own-front+up fingers up` |
| `size` | so many times as far from a pose that stays, which `about` has to name | `size 1.3 about before` |
| `steps` | steps so many times as long, from where she begins or from `about` | `steps 1.2` |
| `arc` | hand, foot or hips so many times as far off the straight way between two key poses; 0 goes straight | `arc 1.4` |
| `curve` | hands go in arcs, without key poses: it finds each way of a hand by itself, from where it all but stands, turns off or turns back to where it does so next, and bows those that are flatter than so much of their length. To the side to which a way bows already, else to the one its neighbours swing to; an arm that is stretched waves like a wing, down through the front and up through the back. Ways of `place` behind it name the side. Begins and ends of the ways stay, and rounder ones too. Goes below the lines that say where the hands are, and above those that hold them on something | `curve 0.2` · `curve 0.17 own-front` |
| `mirror` | her left does what her right did. Without `about` she is led from where she was to where she has to be; `about` a frame mirrors her path too | `mirror` |
| `hand` | the fingers as in one frame of a clip that the game's animators made for her, by how its name ends; `left` or `right` says which hand of it, the other one is mirrored. For `hands`, `left-hand` or `right-hand`, of which only the fingers move, the little one first; `arms` says the same | `hand Dancing01_Loop 405 left` |
| `fingers` | the shape of a hand by numbers, for what no clip has, in degrees. `index`, `middle`, `ring`, `little`, or `fingers` for all four: how far bent at the root, how far further out, and at the tip if that is not to go along with 0.65 of it. `spread`: how far apart. `thumb`: how far aside from the hand, how far across the palm, how far its two joints are bent, and how far it is rolled about its length if that is not to go by where it lies. 0 is straight on, below 0 is bent back. What is not said goes on as before. Or the name of a line `shape`, below | `fingers fingers 80 95 thumb 15 40 40 65` · `fingers heart` |
| `read-fingers` | the four fingers of a hand bend at all three joints, and spread, as her dancer's do in the video, frame after frame. The thumb stays as the lines above have it. `by`, up to 1, is how much of it is mixed into what the lines above give. Where the reading is unsure, and for a dozen frames around, what the lines above give comes back softly; it says in how many frames that is so. The text's line `hands-read` names the reading, which [`src/1_hands/`](../1_hands/README.md) makes | `hands read-fingers by 0.8` |
| `meet` | both hands belong together: a place on the left one and one on the right meet, and stay so while she breathes; each arm goes half of the way. The places are the tips of `thumb`, `index`, `middle`, `ring` and `little`, `palm`, `back`, `knuckles` and `wrist`; ways behind them say how far the right one's lies from the left one's, and `own-` ways go round with her in every frame. Hands stay turned as they are: so set them first, by `palm` and `fingers`, and put this line below `life`, which moves shoulders and fingers | `arms meet index index own-right 0.01` · `arms meet palm palm own-right 0.04` |
| `life` | a moving hold: breath, small drifts and the eyes, as in a clip in which she stands and that goes round, laid on the pose that she has. Hips, back, neck, head, eyes, shoulders and fingers go by it, as far as they are asked for; her feet stay. The number is the frame of the clip that she is in as the dance begins, so that not all breathe as one. With `elbows` behind it, for arms, the elbows too go out and back by so many degrees with each breath, about hands that stay, the right one a little after the left | `life MC_Idle_Loop 80` · `life MC_Idle_Loop 80 elbows 3` |
| `bounce` | her hips go so many times as far up and down on the beat as they do, each time against their own middle over about a beat: what the reading of a video and `steady` have taken out of a bounce comes back, when she is up and when she is down stay as they are, and a slow way down is left alone. For `hips` alone her feet stay on the floor and she goes deeper rather than higher. For `hips,legs` with `hop` she hops: her hips go so much higher that at the top of each bounce the leg she stands on is stretched, and her feet are off the floor by that share of how far she bounces, first the heel over the ball and then the ball too; she lands on a knee that gives way. Who is bent by more than 3 cm at the top is so on purpose, and keeps the rest. It goes below `steady`, and two lines `bounce` do not overlap, as the second would take the first's bounce for hers | `hips bounce 1.6` · `hips,legs bounce 2 hop 0.9` |
| `counter` | counterpose: as the hips sway the chest answers them. `tilt`: how many degrees the line of her shoulders tilts against each one by which a side of the hips goes up; below 0 along with them. `turn`: how many times as far the chest turns on the hips. `hips`, if they are among the parts: how many times as far these tilt. All of it counts from the middle of what she does around that moment, so a lean or a turn that stays is left alone. `lean`: by how many degrees she leans to a side besides, all the while; her left shoulder up, or below 0 her right one. With both `arms` among the parts the shoulders themselves give 0.4 of each degree, one up and one down, as in the game's own dance, and the back gives the rest. Against the hips it bends as an S, so that the head stays over its spot; where she leans the head goes to that side, by some 2 cm at 10 degrees. The face goes along by a quarter. With `arms` the hands stay on the stage, or by the body where they are close to it. Where one line follows another let it come in just the frames in which that one goes, or the chest swings back between them. `chest,head,arms` is the usual part | `counter tilt 0.3 turn 1.6 lean -3` · `counter hips 1.4 tilt 0.5` |
| `drag` | a hand hangs back as its arm sets off, and folds over as the arm brakes, by so many degrees where the arm goes hardest, each a frame after it as in the game's own dance: drag and follow-through. It goes below the lines that shape a hand or say where its palm looks; leave hands out that touch, are held or point at something | `drag 10` |
| `steady` | small ripples go out of her ways, and where she all but stands she stands still, while big ways, hits and landings stay: each goes the calmest way that is nowhere further from what she does than is said. A swing of more than 2.5 times that from top to low, such as a bounce, ends within a fifth of it from where it did; one of less than twice that counts as a ripple. First by how many metres at most the hips go elsewhere, 0 to 0.05, which says nothing if they are not among the parts; then by how many degrees at most a bone is turned elsewhere in the room, 0 to 10: a head and an upper arm by 1.25 times as many, a forearm by 1.5 times, a hand by twice as many, and a finger on its hand by as many. With `level` behind them the hips go the calmest way along the floor only, and rise and sink as they did: so a surge from foot to foot becomes a glide, and the knees go on giving at a landing. For any part; with a chest alone the arms go along. Unless legs are asked for, feet stay as they are, and a leg that is all but straight gets no straighter, or its knee would snap. A leg, with `left-leg`, `right-leg` or `legs`, has its foot and its toes steadied as they are turned in the room, by as many degrees as a chest in each of three ways: where the toes point, how far the heel is up and how far the shoe lies on its side. Here only what goes to and fro by less than 1.4 times what is said counts as a ripple, and where nothing ripples it hardly goes elsewhere, by up to 0.07 of what is said, and where it goes quickly by up to 0.7 of its way in one frame more: on the floor its ball stays over its spot and the lowest point of its shoe as high as it was; in the air its ankle goes as it did, or every tremble of the foot would go on into the knee. Then the knee is steadied, by how far it is swung round the line from hip to ankle, by 1.5 times as many degrees; how far it is bent follows from where hip and ankle are. Where a leg is all but straight the foot is taken up to 3 mm nearer to the hip for that, and steadied by less if it takes more. In Moonlit she is steadied by as much as in the default outfit, as some bones of an arm have a movement of their own there and others do not. It goes below the lines that move her, and a line `held` for a hand that somebody holds below it | `steady 0.01 2` · `hips steady 0.05 0 level` · `legs steady 0 3` |
| `stand` | she stands as upright as in a clip in which she stands. `at` names frames of the dance, best some in which she stands calmly: how hips, back, neck and head tilt in them on the whole, and how her hips are over her feet, is compared with the clip, as she faces, and the difference is taken out in all frames of the line. It goes with her as she turns round, and all that she does herself, such as a bow, stays on top of it. Feet stay, arms go along with the chest. With `sideways` behind the frames only what tilts to her side is taken out, as for a head that looks up on purpose | `stand MC_Idle_Loop at 10-280` · `stand MC_Idle_Loop at 560-680 sideways` |
| `step` | one foot, by `left-leg` or `right-leg`, makes one single step: it lifts in the first frame that is named, goes over by one low arc and lands in the last, whatever it did in between before, such as a hop. Its two key poses are the foot as it stands in these two frames; `up`, and the other ways of `place`, say where the breakdown between them lies, off the straight way. Its lift is seen some 2 frames after the first and its landing some 2 before the last, as an arc begins and ends softly | `step 315-341 up 0.03 left 0.02` |
| `planted` | the ball of one foot stays on the spot where it is in the frame that is named, while the foot swivels on it; the heel goes as before | `planted 362` |
| `roll` | a foot turns at the ankle over the ball that it stands on, so many degrees further than it goes as it is: `inner` or `outer` lays the shoe on that edge, `out` or `in` turns the toes there, `heel` lifts the heel over toes that stay flat, `toes` lifts the toes over the heel, as in a turn on the heel. The ball stays over its spot, or the heel if the toes go up, the lowest point of the shoe as high as it was, and the leg bends for where the ankle comes | `roll inner 35 out 50 heel 10` |
| `held` | the hand of one arm, or of both, stays where it was before any change, and turned as it was, however the lines above have moved the rest of her: for a hand that another dancer holds, when a bow is made deeper. The arm bends for it, and its shoulder helps. It goes below all lines that move her | `held` |
| `look` | whom or what she looks at: `audience`, `left-hand`, `right-hand`, `down` (the floor 2.5 m ahead), another dancer by name, or `read`, where she looked before any change. For `head`, or `chest,head` if her chest is to help a little. Her eyes are there first and the head sets out 4 frames later; the neck does its share as in the clips, and what is only a little aside the eyes do alone. How her head leans to her side, and how it nods within a beat, stay. In a long look her eyes make small jumps, so that she does not stare. Behind it may stand by how many degrees her face points beside it, `left`, `right`, `up` or `down` as the audience sees it, while her eyes stay on it as far as eyes go | `look audience` · `look audience left 20 up 5` |
| `take` | what is done in other frames, or by another dancer, or both, fitted to how long her legs are and how her shoes stand | `take 2600-2690` · `take "The arms change" from Eldreda` |

**A shape with a name.** What a hand often does stands once in the text, in a line of its own, and any line `fingers` may name it:

    shape   fist  fingers 80 95 thumb 15 40 40 65
    change  2640-2800  all  hands  fingers fist

**When it is there.** The first and the last frame that are named stay as they are, and nothing outside of them is touched. Only what begins with the dance's own first frame is wholly there from that one on, unless `comes` is said; her feet then stand elsewhere from the start. `mirror` and `take`, for which feet mostly have to step, come softly there too. Between them a change comes and goes softly, by default in 20 frames each; `mirror` and `take` in 42, as both feet have to step over. Each takes a third of the frames at most. On a written move it comes on the way to the key pose, is wholly there as long as she holds that, and goes on the way to the next. `arc`, and all that goes `about key`, leaves both key poses as they are.

**An accent, but no jump.** Whatever would have a joint go faster by more than 5 cm from one frame to the next, or a bone turn faster by more than 50 degrees, is refused, as `check.exe` calls that a jump; it says the least `comes` and `goes` that are none. In Build 1 a chest turned by 45 degrees needs 4 and 6 frames. From half of a jump on it says that the change is fast.

**Where the audience is.** `look audience` goes to where the review room's camera stands as it starts, 1.7 m high and 8 m before the middle of the stage (`src/shared/agreed.h`). The rehearsal was filmed from lower down, 0.8 m high: whoever looked into that lens looks some 10 degrees down as read, and so at the floor before the audience. Carrying over does not put this right by itself, as it cannot know who looked into the lens and who at the floor. So each section needs its lines `look`.

**From one look to the next.** A short line on top of a long one goes softly from that look to its own and back. Where two follow each other, let the second be wholly there before the first goes, or she looks back in between to where she looked before.

**One on another.** Lines are carried out from top to bottom, each on what those above it made. So `own-front` below a `turn` is where she faces by then. Frames are always those of the timeline, and what stands in lines `move` is the dance before any change; a move that is taken from elsewhere is so too. It says in which order it went.

## What always holds

- **Always from the movement before any change.** A line `changed` in the text that comes out names the folder of that dance, with a checksum, and `changed-by` says what is in it. So a line can be altered or taken out, and the result changed again: it begins from there, and nothing is laid on twice. With all lines gone, or `by 0`, every file is the same as before, bit by bit. Whatever was done to these frames after the change, such as clearing arms, has to be done anew. If that dance before is gone or is another, it is refused. A section that is carried over anew has no change in it any more, and carrying over takes these lines out, or cuts them to the frames that are left.
- **Time goes forwards**, and smoothly: at both ends of the frames as fast as before. More than 3 times as fast or as slow is refused. Between two frames she is on the curve through those around them, turns by their quaternions. A face goes by the song and stays.
- **A foot that stands does not slide.** She steps when she did; each stand gets one spot, where the change would have it on average. One that reaches over the change's ends stays where it was. With `mirror` and `take` each foot goes over by a step of its own, and back. Where such a foot goes along the floor all the same, as with legs that are mirrored under hips that are not, it says by how much.
- **No sole gets into the floor by more than all of another movement.** With `by` above 1 a foot goes further over the floor and higher, but no further down and no further tilted than with 1; it says how much is missing.
- **Legs** are bent to where the feet are to be. Where one is too short the hips come down, by a quarter of a leg at most; more is refused, and it says by how much.
- **A foot** that is bent further on its shin than feet go, by more than 60 degrees in all, is told at the end with its frame and the lines that move it there: `HER LEFT FOOT IS BENT`. That goes by how she is after all lines, as one may take back what another did, and it is told too if it was read so. It is not held: with a foot that stands somewhere the shin has to go elsewhere, and that is for whoever writes the line. The check calls the same a fault.
- **Knees and elbows** bend one way, by 4 to 150 degrees. What would go further is held, and said; from 45 degrees too much on it is refused.
- **A wrist** that is bent by itself goes back by 85 degrees and towards the palm by 80, to the thumb by 30 and to the little finger by 45, and twists by 95 to either side. It is held there in the same way, and the small bones along the forearm share its twist as they do in the rest of the dance.
- **An arm that is too short** gets as near as it can, and it says by how much it falls short. Its shoulder goes up with it as the game's animators have it.
- Both outfits get it. What Moonlit moves by itself is changed there too.
- Hair and clothes hang on her as they did, and go wherever she is taken; how they swing by then is for the step after this one.
- Nothing is asked of what is touched by a line `reach` or `hold-hands`: it only says that somebody should look.

## How far each kind goes

Tried on Build 1, which has much walking and turning in it, for all three. Up to the first number `check.exe` finds nothing new in the body; from the second on it looks bad or is refused.

| Kind | Fine up to | Beyond that |
|---|---|---|
| `later`, `earlier` | 8 frames in a stretch of 160 | 20: up to 1.4 times her pace. 40: up to 2 times, which looks hurried. Beyond 3 times refused |
| `moving-hold` | 8 frames between key poses 40 frames apart | the way to the next pose becomes so much faster: 1.6 times her pace at 8 |
| `place` of the body | 0.2 m | 0.3 m: a foot that stands over the end of the change stays 30 cm behind. Where a leg is too short by a quarter: refused |
| `place` of the hips | 0.35 m down; up next to nothing, as her legs are almost straight | |
| `place` of a hand | 0.08 m up | 0.15 m: a shoulder too high, the hand 2 cm short. To the front from 0.1 m on hands fall short by 8 cm and arms get into clothes |
| `turn` of the body | 30 degrees | 45: the hips are turned by as much against a foot that stands, as she makes no steps of her own for it. 60: a foot slides. 90 is bad |
| `turn` of chest or head | 60 degrees | 90: the head sways. Arms go along and may get into clothes |
| `size` of chest and head | 1.6 for the body; long hair tips over with the head at that, until its swing is worked out anew | 3: arms 7 cm in clothes |
| `size` of the arms | 1.1 | 1.2: elbows are held by up to 25 degrees. 1.4 refused |
| `steps` | 1.3 | 1.5 refused. Shorter ones for all three lead them into one another: 0.8 was too short |
| `arc` | 1.3 | 2: hands fall short by up to 12 cm, arms 7 cm in clothes |
| `curve` | 0.2, as in the game animators' own dance, whose arms bow by 0.13 to 0.37 | 0.5 is the most it takes. Stretched arms reach only part of a wide arc |
| `life` | `by 1`, as in the clip: 2 to 5 degrees in the back, up to 2 cm in the hips | not tried |
| `life` with `elbows` | 3 degrees all through the Intro; the game's clips have 1 to 6 | 15 is the most it takes. An arm that is all but straight shows nothing |
| `bounce` | 1.3 to 1.8 with `hop 0.9` in Chorus 1, where the dancers hop on one leg on each beat; 1.3 to 2.4 without a hop, and 3.2 with `hop 0.7` for Dracaene | 4 is the most it takes, and 10 cm off her middle. It comes in 8 to 14 frames; a hop needs 14 |
| `counter` | `tilt 0.9` and `turn 2` in a sway where the feet are close; on a wide base `tilt -0.4`. `hips 1.5` over 3 degrees | more than 10 degrees of tilt, 12 of turn and 6 of the hips are more and more held back; all three numbers end at 3. `lean` comes on top of that, was looked at up to 10 degrees, and ends at 15. A joint of the back bends by 10 degrees more at most for a tilt; beyond that the head gives way. A hand gives way by up to 3 cm where its arm is nearly straight, or the elbow would jump |
| `drag` | 6 for small quick hands, 12 for slinky ones; the animators' go by 6 to 15 | 40 is the most it takes. Arms that swing slowly drag their hands by less than is said |
| `steady` | `steady 0.01 2` all through the second half of Verse 1: a hand is then up to 3 cm elsewhere, 1.2 on average | small moves that are meant go too once they are smaller than twice what is said from end to end. Hips bounce by 0.4 cm less than before, of 3 to 8. Where an elbow is held it may turn its hand by 0.6 degrees more than is said. A ripple that an arm has in Moonlit alone stays. A slow drift within what is said gets less, but does not stop altogether. `legs steady 0 3` through the Intro and Verse 1: of the small to-and-fro of the knees' swing nothing is left, of a foot's turn a quarter and of its tilt a half; thighs and shins rock by three tenths less often, as the rest of that comes from where hips and ankles go. Of a foot's turning what goes to and fro by up to 1.2 times what is said is a ripple, and from 1.4 times on it is meant: heels that lift by 2 cm in small steps come as high, but one that sinks only half way before it is lifted again may lose some 4 mm, and a shoe that is flat stays flat |
| `stand` | 13 degrees in the back, and hips 9 cm over the feet, in the Intro | 45 degrees between the frames and the clip: refused, as she does not stand there |
| `hand` | any shape that a clip has; in 8 frames in the Intro | the wrist stays as it is; `bend` or `palm` turns it |
| `bend`, `palm` | a hand bent back by 77 degrees over an arm that is held up, in 14 frames. Where an arm moves much, `palm` may ask for more than a wrist can: then it is held, and it says by how much | 85 degrees back is as far as it goes. The arm does not help: if a palm cannot get there, turn the forearm by `left-arm turn` first |
| `look` | 45 degrees to a side of the chest, 50 up, as out of a bow, and 30 down | she falls behind, softly, and never goes beyond 60, 65 and 40; it says by how much. Where the way there is so long that the head goes by more than 650 degrees a second, it says so |
| `fingers` | from 40 degrees back to 110 to the palm. A thumb laid over a fist was looked at on all three | fingers may go into the palm or into each other: nothing looks for that |
| `read-fingers` | a fist: WiLoR stops at some 80 degrees a joint, and what is beyond 45 is stretched so that it comes to 90 | it does not know the hand itself: how it is held is up to the lines above. A hand that two sizes agree on and that is hidden all the same is taken for seen |
| `meet` | fingertips that were 10 cm apart, two fists before the chest | it knows no thickness of fingers and clothes: say how far apart. Where an arm is too short, it says by how much |
| `step`, `planted` | a step of 24 frames over 13 cm, 4 cm high; a spot 3 cm from where the foot was. Lines `step` go below what moves her, so that the arc is as high as they say | further is not tried. The hips do not go along: `hips place` shifts her weight over the other foot before this one lifts |
| `roll` | `inner 35 out 50 heel 10` under a leg that is stretched far aside, in 16 frames | `inner` 60, `outer` 40, `out` 80, `in` 50, `heel` 60, `toes` 40 are the most it takes. It comes on top of how the foot is turned already, and is told where shin and foot are bent against each other by more than 60 in all |
| `held` | a shoulder that goes 18 cm to the front in a bow | not tried; where the arm is too short it says by how much |
| `mirror`, `take` | a stretch at whose ends she stands about still | where she walks there: refused, as her legs would lack 60 cm. For chest and arms alone it goes everywhere. Hips may be turned by up to 70 degrees against a foot |

`check.exe` compares skating with the dancer's video, at the video's time. So it calls it skating when a changed foot steps at another time than there, or by a step of its own for `mirror` and `take`; look at these.

## A new kind of change

A file here with one `struct kind` in it, and its name in the list at the top of `kinds.c`. That is all; `kinds.h` says what it is given. Its function only says how she would go if the change were wholly there. Who, which part, how softly, by which share, standing feet, legs, joints, both outfits and the way back are done for it by `lay.c`. What takes long and is the same in all of her outfits goes into `kept`: made for the first one, it is taken again for the others, as `steadied.c` does.

| File | What it does |
|---|---|
| `change.c` | takes the command, says what was done |
| `lines.c` | finds the lines, and carries them out on each dancer in each outfit. For a program that stays open it keeps what each line made, and carries out anew only those that have to do with a new wording |
| `kinds.c` | the list of kinds, and what they share |
| `time.c`, `elsewhere.c`, `turn.c`, `size.c`, `mirror.c`, `take.c`, `hand.c`, `life.c`, `bounce.c`, `counter.c`, `drag.c`, `steadied.c`, `stand.c`, `step.c`, `wrist.c`, `held.c`, `look.c`, `fingers.c`, `read_fingers.c`, `meet.c`, `roll.c`, `curve.c` | the kinds: `later`, `earlier`, `moving-hold` and `time`; `place`; `turn`; `size`, `steps` and `arc`; `mirror`; `take`; `hand`; `life`; `bounce`; `counter`; `drag`; `steady`; `stand`; `step` and `planted`; `bend` and `palm`; `held`; `look`; `fingers`; `read-fingers`; `meet`; `roll`; `curve` |
| `dancers_hands.c` | for `read-fingers`: how a dancer's fingers are bent by the reading, calmed, and in which frames that is sure |
| `finger_turn.c` | how the bones of a finger are turned for so many degrees |
| `steady_legs.c` | for `steady`: the legs, their feet first and then their knees; `steadied.h` is what it and `steadied.c` tell each other |
| `soles.c` | the soles of her shoes under a foot that is turned, for `roll` and `steady` |
| `steady_number.c` | for `steady`: one number that is a thing of its own, as how far a heel is lifted: it goes elsewhere only by as much as it ripples there |
| `steady_way.c`, `calmest_way.c` | for `steady`: how far a way may go elsewhere in each frame, less where a big swing turns; and the calmest way in that room. All bones are steadied at the same time, on all cores and not on the graphics card: for 42 ways of 1,773 frames the card was slower, as each way is one long system of equations; and cut into windows, of 64 to 256 frames with 40 to 300 more on either side, it was no quicker on the cores and came out up to 0.8 to 1.8 degrees elsewhere. A program that stays open keeps each way with its walls, and looks for it again only around the frames in which a wall is another one: tied to the old way at both ends, and in more frames until nothing is felt there |
| `when.c` | in which frames a change is there, and how much of it |
| `sudden.c` | whether it comes or goes so fast that it is a jump |
| `lay.c` | lays it on her: the parts that are asked for, hips and legs |
| `joints.c` | how far knees, elbows and wrists bend, and the small bones that go with a wrist |
| `feet.c` | where feet go |
| `small_bones.c` | the small bones round knees, elbows and shoulders, which go on as they do in the rest of her dance |
| `body.c` | a dancer in one outfit: which bone belongs to which part, and how they go |
| `warp.c` | time that goes otherwise |

The lines are read by `dance_changes.c` in [`src/shared/`](../shared/README.md), which knows no kind; the command, the files, the keys and a leg that is bent come from there too, and so does the dance as it was before any change (`before.c`).
