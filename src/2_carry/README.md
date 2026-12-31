# 2_carry: a section, carried over onto the three

- **In:** the name of a section; the dance's text file from `dances/`; from `data/` what it names: the three in both outfits and their dances, the movement as it is stored and the figure on whose skeleton it is, the video's camera; and what was read of the section by [`src/1_read/`](../1_read/README.md)
- **Out:** in `data/8_carried_over/<section>/` the whole dance with this section in it, and a dance's text by which the review room shows it

      build\tools\carry.exe [--frames <first>-<last>] [--reading <folder> | --earlier] [--movement <folder>] [--into <folder>] [--data <folder>] [--dance <file>] "Build 1"

It takes about 2 s for a section. At the end it says how to see the result, such as `build\RedreamingAngel.exe --dance "...\data\8_carried_over\Build 1\redreaming-angel.txt"`. `check.exe` takes the same `--dance`.

| Option | What it changes |
|---|---|
| `--frames 1200-1440` | these frames of the timeline instead of the section's; 100 at least |
| `--reading <folder>` | another folder with a `.reading` of each dancer than `data/7_read_again/<section>` |
| `--earlier` | goes by the readings that the lines `reading` of the dance's text name: earlier ones, and those that [`1_read`](../1_read/README.md) made, whose outlines are called `dancers.outlines`. Frames that none of these lines covers do not go by the video: they stay as they are, and it says which |
| `--movement <folder>` | another movement to lay the section into than the one that the text names by `movement` |
| `--into <folder>` | another folder for what comes out |

A second section goes on top of the first if `--dance` names the text that came out of that one.

All steps up to the check, one after another, are started by [`build\tools\make.exe`](../8_make/README.md).

**Nothing is written over.** A folder that is there already is refused, and the new one gets its name once all of it is written. Outside the section every number of the dance stays as it was, bit by bit. Within it, so does what no reading gives: fingers, eyes, face, hair, skirts and chest.

## What comes out

| File | What it is |
|---|---|
| `<dancer>.motion` | the movement on the skeleton that it is stored on; `movement.h` says how it is laid out |
| `<dancer>.dance`, `<dancer>.Moonlit.dance` | the same on each one's own bones, for either outfit |
| the dance's record, `<name>.made`, with its code beside it; for a dance that is a text, that text | as it was, but for where the movement and the dances lie, which are these |

## The steps

1. **Onto the skeleton that the movement is stored on.** Of the three ways in which a dancer was read each counts by how steady it is. Where the hips are is said by the middle one of the three, and what goes towards the camera or from it counts by half, as one camera sees that worst. What was read is put as a camera that never moved would have seen it, if `<camera>-moves.txt` beside the video's camera says how it did ([`src/1_camera/`](../1_camera/README.md)). While a shoe stands flat, the lower edge of the dancer's outline says how far away it is, which the reading knows to some 10 cm only; in between the reading goes on, put right evenly, and where one foot takes over from the other what the two say goes over softly, so that neither leaps. In a leap neither shoe says anything, and nobody can be pushed in the air: from the last frame on the floor to the first one after it all of the dancer goes evenly over the floor, on the line of sight on which they were seen, and only how high they come is as it was read. Then all is evened out, gently: a dead stop still takes an arm 4 frames and a hand no more than 5. What only shakes about its own slow way is calmed, so that nobody twitches who stands still; what goes further than some 6 to 14 mm, or 1.3 to 3.3 degrees, from that slow way is danced and stays as it is. It is laid on the studio's floor and set onto our stage. Every bone is turned as the dancer's; the neck, which is two bones in the reading and one here, points where both do together; shoulders, elbows and wrists are put right by how the game's animators have them. Feet that stand are held where they stand, and the hips go with the foot that carries them. Where that is goes by the ball of the dancer's foot, and is found for all stands of the section together: how the two feet stand to each other counts most, then how far each step goes, and last where on the floor that is. So where feet would stand more than 10 cm otherwise to each other than the dancer's, the places on the floor give way, but only in the seconds around it. At both ends the section gives way softly to what is there. That is never done in a fast stretch of a move: if all of them go fast there, the section goes over up to 36 frames further in, as they settle or in a moving hold if the lines `move` say where that is, otherwise where they are calmest. It says so, and what is cut off stays as it was. With `--frames` it goes over exactly there. A foot that stands does not slide meanwhile: it goes over with its next step.
2. **Shoes onto their soles.** Of the shoes as they are drawn, in both outfits, no sole goes deeper into the floor than in the game's clips when somebody just stands, 2 mm, and none that stands floats over it.
3. **Onto each one's own bones.** Limbs keep their own length; feet stand where they stood, and hands that meet or touch a face still do.
4. **Hands that reach something**, if the dance's text says so.

The AI model blunts both ends of a step: the foot creeps off before it leaves, and still glides on after it landed. Where a foot stands is measured while it surely lies still, but ours is held there from the touch on, up to three frames sooner, and until it leaves. A line `foot` with `stands` or `air` says it to the frame.

In high heels the ankle cannot come up as far over the ball as in flat shoes, so over the same stride a leg of ours has to be longer. So that the hips are not drawn down by it, a foot whose leg would be stretched further than the dancer's stands up to 12 cm nearer. All of a stand comes nearer by as much, and every other stand keeps its place.

A dancer in flat shoes turns on the ball of a foot with the heel high up. The feet of the three slope already in their high heels, so theirs goes up as the dancer's does for half of the room that there is, from there on less and less, and never past the upright. That holds for a foot that carries her, or both of them. In the air it is the ankle that has no more room, however low the foot is: there it points nearly in the line of its shin, as in the game's clips. So does a foot that rests while the other one carries her, with its heel up far more than that one's: it stands on the tip of its shoe. The floor lets go of a foot over some frames, or it would snap round in a kick; and toes never point further down than their foot.

Steps 1 to 3 are what the earlier project did in Python and C#. The movement goes over a skeleton that none of the three has, because all the rest of the dance is stored on it, and a section has to go over into that.

## What the dance's text says of it

The text explains each of these lines where it stands.

| Line | What for |
|---|---|
| `stored-on`, `movement`, `stretches` | the files that the movement lies in |
| `studio-floor` | how the studio's floor lies on our stage |
| `shoulders` | somebody's shoulders go so much higher than usual in the game's clips for an arm that is lifted so high. That is where they start from; what the dancer does otherwise than usual is added |
| `lost` | from when until when a dancer cannot be seen at all: how far away they seem to be then does not count, and is taken from before and after |
| `elsewhere` | from when until when a dancer stands off the place that the studio's floor gives, as the audience sees it: `elsewhere 2078-2196 right 0.24 back 0.12`. Two thirds of a second before that the way there begins, and as long after it the way back ends. A foot stands as far off as is right in the middle of its stand, and gets there by the step before; so choose frames in which one stands there with both feet. Steps and reaching hands are made for the new place |
| `foot` | which foot stands, is in the air, drags along the floor, or is lifted and how high, where the reading has it wrong |
| `reach` | from when until when a hand is at a cheek, at a hip, or in another dancer's hand |

A hand that reaches something is on its way for a third of a second before and after. The shoulder girdle helps a little, 6 degrees at most, and then the arm bends: always at the elbow, and that one way only. Where the arm is too short, or would have to bend further than an elbow can, it says by how much. Two hands that both have a line for each other meet halfway, in the frames in which both lines hold; in the others the one goes to where the other is in the end, whatever that one does itself. Three hands that each go to the next in a ring are refused. Of two held hands each palm lies against the other; which way they look is what is easiest for both wrists, so that no forearm has to twist for it.

A foot whose last stand ends less than half a second before the section does counts as standing until the end, where the next section has it, if it is still at that spot by then. If it lifts in between and comes down there again, a line `foot` with `air` and one with `stands` say so. If it has gone more than 4 cm away by then, it is on its way in a step that goes on over the end: it stands where it stood, and goes over with that step. Once it stands for the last time it stays there, however late that is. At the beginning of a section the same holds.

Lines `change` are handed on as they are: [`src/2_change/`](../2_change/README.md) carries them out afterwards. The frames that are carried over hold no change any more, so the text that comes out says so.

## What it does not do yet

- keep arms out of the clothes: [`src/3_clear/`](../3_clear/README.md) does that afterwards. A hidden dancer's arm is a guess of the AI model and may well lie in a skirt
- have the chest go along with the new movement: `clear --chest` does that, in the same step
- have hair and clothes swing by the new movement: [`src/3_swing/`](../3_swing/README.md) does that, after `clear --chest`
- keep two apart on the way in or out of a section, while the one dance goes over into the other: in "Pre-chorus 1", carried over from the earlier readings, two come as near as 33 cm. There, and up to "Post-chorus 1", the dance is better than its readings, and `make.exe` does not carry them over (`better-than-read` in the dance's text)

## The files here

| File | What it does |
|---|---|
| `carry.c` | takes the command, runs the steps and says what it did |
| `cast.c` | opens all that is needed |
| `taken.c` | makes a reading ready: evened out, on the floor, all parts of the video joined |
| `hips.c` | where the hips are, and calm while both feet stand |
| `calm.c` | tells what is danced from what only shakes |
| `sole_lines.c` | how far away each shoe is by its lower edge in the dancer's outline, and where that cannot be seen |
| `flights.c` | in a leap, takes a dancer evenly over the floor |
| `soles.c` | while a foot stands, puts it as far away as its sole is, and the hips with it |
| `onto_stored.c` | step 1 |
| `edges.c` | where in the section the one dance goes over into the other |
| `ways.c` | where each dancer goes on our stage |
| `stands.c` | which foot stands when |
| `stances.c` | where each foot stands, for all stands together |
| `feet.c`, `footwork.c`, `legs.c` | set feet down and hold them, and have hips and legs go along |
| `heel.c` | how far a heel goes up in her own shoes, on the floor and in the air |
| `neck.c` | how far a neck bends |
| `limbs.c` | shoulders, elbows and shaking hands |
| `beside.c` | the small bones round the joints, as the clips of the stored figure have them |
| `shoes.c` | step 2 |
| `onto_her.c`, `wrists.c` | step 3 |
| `reach.c`, `arm.c` | step 4: where the hands are to be, and one arm that is bent for it |
| `goes_out.h` | how far an arm goes out for something that is nearly beyond it, so that no forearm snaps |
| `stored.c` | the stored figure |

Anybody's bones (`skeleton.c`), a limb that is bent (`bend.c`), a movement as it is stored (`movement.c`), places and turns in doubles (`exact.h`) and what writes the result (`keep.c`, `result.c`) come from [`src/shared/`](../shared/README.md).

All is worked out in doubles. Each dancer, and each stretch of the dance, is worked out by a core of its own; with one core the same comes out, bit by bit ([decision 3](../../docs/adr/0003-plain-c-on-all-cores-first.md)).
