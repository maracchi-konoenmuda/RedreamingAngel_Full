# 3_swing: hair, capes and skirts that go along with the dance

- **In:** the name of a section; the dance's text, with its lines `hangs`, `kept-off`, `goes-together`, `turns-at-most` and `sways`; from `data/` what it names: the three in both outfits and their dances
- **Out:** in `data/8_carried_over/<section>, swung/` the whole dance, with hair and clothes of this section anew, and a dance's text by which the review room shows it

      build\tools\swing.exe [--dancer <name>] [--bones <names>] [--frames <first>-<last>] [--into <folder>] [--data <folder>] [--dance <file>] "Build 1"

| Option | What it changes |
|---|---|
| `--dancer Lindverne` | only hers are worked out; the others stay as they are |
| `--bones "*_Hair_D_*"` | only the bones that are called so are changed, with `*` for any letters and `?` for one; all else of hers stays. It is for a single lock that hangs wrong in a section that is accepted. Everything still swings along while it is worked out, and over the last 45 frames these bones go back to where the dance has them. A name that fits nothing that swings is refused |
| `--frames 1200-1440` | these frames of the timeline instead of the section's |
| `--into <folder>` | another folder for what comes out. One that is there already is refused: nothing is written over |

How long it took is printed for each of them and in all, and how much of it went to long hair. The graphics card does part of that: for Chorus 1, 25 s of the dance, all of Eldreda takes 13 s with it and 19 without, and is the same bit by bit.

## When

After the arms and the chest, as both hair and clothes hang on them; and before the arms are cleared for good, as the skirt then lies where it will:

    .\build\tools\carry.exe "Build 1"
    .\build\tools\clear.exe --chest --dance "data\8_carried_over\Build 1\redreaming-angel.made" "Build 1"
    .\build\tools\swing.exe --dance "data\8_carried_over\Build 1, cleared\redreaming-angel.made" --into "data\8_carried_over\Build 1, swung" "Build 1"
    .\build\tools\clear.exe --dance "data\8_carried_over\Build 1, swung\redreaming-angel.made" --into "data\8_carried_over\Build 1, done" "Build 1"

It may be done as often as you like: what hung there before counts only up to the section's first frame.

## Two ways to swing

The game's own settings are made for walking. By them a skirt goes 3 to 5 degrees to and fro in a dance, and looks like cardboard. So there are two:

| | [`src/shared/swing.c`](../shared/README.md#what-swings) | here |
|---|---|---|
| **when** | live, while the review room runs | once, and stored with the dance |
| **what** | all that her clips leave still while she stands or is driven | in the dance: hair, capes and skirts, by the lines `hangs` |
| **how** | as firmly as in the game | softer, by numbers found on the game's own clips of her |

From the settings it takes only which bones hang in one line, how long and thick each piece is, how far it may turn, and which round bodies on her it is kept out of.

## How it goes

Each piece is drawn to where it would be if it had only gone along with what it hangs on, and is calmed and held by the air on its way. So it lags behind, swings on past, and comes to rest. As she leans it goes down, as far as she leans from how she stands. Four steps make a frame. In each, all is pushed out of her body and of the floor and set straight again, eight times.

- **How deep it may be.** Some of it lies in a body even as she stands in the game. So deep it may always be; pushed out all the way it would stand off her in a bump.
- **A skirt** (`ring`) keeps out between its strips as well.
- **A short tight skirt** (`tight`) is carried by her thighs. Turned alone, as other skirts are, the top of a lifted thigh would cut it; in the game's clips its strips also slide up her hips and get shorter. So where they are is taken from all the moments of her own clips at which her thighs are much the same, and that alone is what they are drawn to. Where a thigh goes as in none of the clips, the skirt is lifted off it like a hinged flap. What lies on a strip (`turns-with`) goes with it. For this one, places and sizes are stored too.
- **Long hair that lies on her** (`on-her`) comes last, when the clothes that it lies on hang where they will. It is kept off her as she is drawn, triangle by triangle, and not off round bodies; and off the back of her cape, whatever the front of that does. What she `takes-off` for the dance holds nothing up. Six steps make a frame. After it is evened out it is moved off once more where it still lies too near. But where a lock is between her arm and her hip and is pushed one way in one frame and the other way in the next, pushing on does not help: there it stays in her for some frames, at most by some centimetres, and is not thrown to and fro.
- **As while she idles** (`sways`). In the game's standing clip hair goes to and fro by 4 to 35 degrees; what only hangs on somebody who stands does so by 0.2 to 5. So in the frames of such a line each piece is not drawn to how it hangs as she stands, but to that and, on top of it, what its bone does in the clip beside its own middle there, by the share that is asked. Only the goal sways: hair lags behind it, swings on and is kept out of her as ever. By a share of 1, in the Intro, the hair of Lindverne and Dracaene goes about as far as in the clip (1.1 and 1.0 times, the median of its bones). Eldreda's goes 1.3 times as far, and some pieces of her long hair up to 2.7 times: a smaller share holds that back. The clip goes on in the frames before the dance, so that hair is flowing in the first one already. What a clip leaves still, and what her thighs carry, does not sway.
- **Evened out.** What slips off an arm does so within a frame or two. So each turn is evened out over the frames around it: 4 on either side, and 8 for what is `long`. That lets it back into an arm or a thigh by some centimetres at a few moments, in the earlier dance too.
- **Hair kept off arms** (`kept-off`). The game's settings keep hair off the head, and hardly any off an arm, a hand or a shoulder. Such a line adds a round body on one bone for all that hangs by some settings, and more spots along each piece. What it names gives way softly: no faster than 2.5 m/s, and what pushed it does not throw it; so a very quick hand may still go through a lock for a frame or two. It turns no further than 52 degrees from how it is drawn to hang, and one that was lifted sinks again. After it is evened out it is moved off once more, over the frames around, as the hair that lies on her is; a short lock by no more than half its length. Hair at the skull has to stay there, or she is bald where a hand goes by: `turns-at-most` holds such bones. A hand that is in her head itself no hair can cure. For hair `on-her` such a line changes nothing, as that is kept off all that is drawn.
- **Locks that go together** (`goes-together`). Pieces whose ends hang within 8 cm of each other as she stands take on some of each other's speed, the nearer the more, and are softly held between 0.6 and 1.5 times as far apart as then; at the tips less, or all of it would swing as one stiff bag. Of hair `on-her` all pieces that are equally far down share their speed anyway; with such a line only half as fast, and besides each with its own neighbours.
- **Tipping points.** Where cloth meets an arm or a leg, the hem of a cape may go to either side of it, and which one hangs by the last digit of a number. The same section gives the same bytes each time; but a dance that is otherwise by a hair may have a hem elsewhere for a second.

- **How near it comes to the earlier hair and clothes.** From the same body, nearly all hangs within hundredths of a degree of them on the average. A cape in the air, and still more the long hair, which lay on that cape when this was measured, depart further, and by the last digits alone: let her body turn otherwise by a hundred-thousandth, and in Drop 1 the long hair hangs a degree elsewhere on the average, and a single lock for a moment as far as it can go.
- **A head that leans far** does not hold the long hair up. Held still in seven poses of the dance and of a changed move, leaning 30 to 41 degrees, all of it together comes to rest within some 6 degrees of how it hangs when she is upright, as seen in the direction of the lean; if it only went along it would be up to 41 degrees off. What is left is how it is styled: even upright its locks go some 30 degrees across that direction, and up to 22 along it. Single locks lay up to 18 degrees further out, on the back of the cape that she wore then. In a changed move that seems all but held it still flies, as larger moves of the head throw it further.
- **How far hair falls** is a balance: `down` against `back` times itself, and against how long its pieces are. With more `down` than it needs, long hair swings through to the other side: at twice the weight, 32 degrees too far. Short hair that is drawn back fast, as the locks at the sides of one dancer, hardly falls, in the accepted dance either. The lock down the middle of Eldreda's back is drawn back 1.7 times as firmly as its neighbours, and with the same `down` it stayed up over her head like a hook in the bow of Verse 1 while they fell; with 1.7 times 1.7 as much, 29 and not 10, it goes along with them.
- **What has to hang straight down however far she leans** needs `down` as large as `back` times itself times the length of a piece in metres. For the straps at the back of Eldreda's waist, whose pieces are 0.153 m long, that is 16 × 16 × 0.153 = 39: with 22 one of them pointed up in the bow of Verse 1, 134 degrees from straight down, and now none goes above 90.

**Where a section begins** it goes on from there. It is worked out from 150 frames earlier, beginning with where hair and clothes are in the dance and how fast they go; after so long nothing is left of how that began. If the dance before the section has them otherwise, as nobody worked them out there for this body, that is told, and goes over within 45 frames. The first section of the dance begins hanging still.

**Where it ends** nothing goes over yet, unless `--bones` is said: the next section has its hair and clothes as they were. Working out that one too cures it, or [`join.exe`](../4_join/README.md), which `make.exe` has do so. Behind the section's last frame the dance that is there counts, as evening out looks 8 frames ahead.

**What stays.** Every frame outside the section, and all that does not hang, is the same bit by bit. One core gives the same bytes as all, and as the graphics card.

## What hangs how

That stands in the dance's text, for each dancer, and what each number means there above the dancers. The settings are asked by name, without the ending `_UI`. What only one outfit has, or has otherwise, is worked out for that; all else is stored with the default outfit and counts in both. A line that names nothing of hers is refused.

## The files here

| File | What it does |
|---|---|
| `swinging.c` | takes the command, goes through the dancers and says what came out |
| `section.c` | one dancer in one outfit: the frames before the section, the section, and laying it on the dance |
| `hanging.c` | which bones hang, on what, by which line, and how they hang as she stands |
| `follow.c` | the steps: lagging behind, swinging on, setting straight, and evening out |
| `together.c` | has locks that hang side by side go as one |
| `spots.c` | the spots by which all that is kept out of her |
| `sways.c` | how hair and clothes sway in a clip in which she stands, and when they do so in the dance |
| `led.c` | how her thighs carry a short tight skirt in the game's clips of her |
| `tight.c` | lifts such a skirt off her, about where it hangs |
| `on_her.c` | the points of long hair that are kept off her and her cape, and how what pushes them turns the pieces |
| `surface.c` | what the hair lies on: the triangles of her and of her cape as they are drawn in a frame |
| `near.c` | the triangle that is nearest to a point, by a tree of boxes round all of them |
| `moved_off.c` | moves evened-out hair off her, or off the round bodies of the lines `kept-off`, for good |
| `by_card.c` | has the graphics card push it in all frames at once |
| `stage.c` | where her bones are on the stage in each frame |
