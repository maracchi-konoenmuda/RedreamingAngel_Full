# Redreaming Angel

The dance of the three Sunbringers to the song ReDreaming Angel, and the words for making and judging it.

## Language

### Who is here

**Sunbringers**:
The three characters who dance together: Eldreda, Lindverne and Dracaene. They share Sunbringer as their last name.
_Avoid_: Sunbringer for one of them alone; forms, side characters, NPCs

**Eldreda**:
The Sunbringer who begins chorus 1 at the left. The game's own files call her Sunbringer.

**Lindverne**:
The Sunbringer who begins chorus 1 at the right.

**Dracaene**:
The Sunbringer who begins chorus 1 in the middle. The game's own files call her Campus Lead.
_Avoid_: Campus Lead

### What she wears

**Outfit**:
One complete set of a character's clothes. A dance may leave a part of the default one off, as ReDreaming Angel does with Eldreda's cape.
_Avoid_: Skin, costume

**Moonlit outfit**:
The second outfit that each of the three Sunbringers has. Eldreda's is a short dark top, blue and white skirt and brown boots; no cape belongs to it.

**Further outfit**:
One more outfit of a dancer, to be chosen in the review room. It has no dance of its own: in it she dances as in her default outfit. Only how her chest gives way is worked out for it by itself, as other clothes lie on her. Eldreda's is the black one: a fitted tunic with straps, trousers, belts and pouches, from a mod of the game.
_Avoid_: Third outfit, mod

### How she is drawn

**Drawn look**:
How the game draws its characters: steps from lit to shadowed, outlines, shine and light along the edges.

**Matcap**:
A picture of a ball, from which metal and gloss take what they mirror.

**Reference sheet**:
The three side by side on plain ground, from the front, the side and behind, with their names, heights and colors.
_Avoid_: Model sheet, turnaround

**Layer**:
One of the pictures that give the reference sheet when they are laid over each other: the backdrop, one of the
three alone, or the callouts: names, heights, marks and color samples. All are as large as the sheet, so nothing has
to be shifted.

**Cover**:
How much of a pixel somebody fills: all of it within her, a part of it at her rim, nothing beside her.
_Avoid_: Alpha, mask, which says where something may be changed

**Cleaned colors**:
The colors of a piece of clothing without the stairs and bands that packing left in them. The game's own stay beside them.

### The song and going about the stage

**Section**:
A named stretch of the song, such as Verse 1 or Drop 2, that begins and ends on a bar.
_Avoid_: Part, which is what one of the three dances; phase, segment, bridge

**Plain floor**:
The dark floor with dots, lines and numbers on which the dance is judged: its faults are seen best there.
_Avoid_: Normal stage, test stage

**Ray-traced stage**:
The concert hall with its set, screens and lamps, whose light is worked out ray by ray, and the dancers in it. F8 changes between it and the plain floor.
_Avoid_: Hall for what is shown to others, new stage, MMD stage, render

**Film**:
A section with its song, saved as a video that is watched elsewhere.
_Avoid_: Video alone, which is the rehearsal video; recording, render

**Haze**:
Thin, even mist in the air of the ray-traced stage, by which a beam of light is seen from the side.
_Avoid_: Fog, smoke

**Crowd**:
The people with light sticks who fill the ray-traced stage and move to the song's beat. They are calm, or they jump in the bars that the dance's text names.
_Avoid_: Audience, which is where one looks from and what the game's file calls its places; fans

**Driving**:
Moving a character over the stage by keys; they do it by their own clips.

**Pace**:
How fast a driven character is asked to go: to walk, to run or to sprint.

### How a dance is said

**Dance's text**:
All that a dance says of itself: its song, sections, moves, dancers and wishes. It is code in C, in a folder of its own in `dances/`, though it is still called so; that of an earlier result may be a text file.
_Avoid_: Script, configuration

**Wish**:
What is to go otherwise than it does: one call in the dance's text that says who, which part of her, when, and what by how much. They are carried out from top to bottom, each on what those above it made.
_Avoid_: Line, but for a wish in a text file; change, which is the step that carries wishes out

**Record**:
What the programs write beside a dance that they made: where it lies, which code made it, and what was changed and made anew in which frames.
_Avoid_: Log, which is what the steps said; manifest; text, as it is no part of what a dance says

**Block**:
All bones of a dancer in all frames of a dance in one piece of memory, each with its matrix that says where it is, so that they are worked out at once.
_Avoid_: Track, which is one bone's way in a file; pose, which is one frame

**Stress dance**:
A made-up dance with thousands of wishes over the whole song, that nobody is to see. By it a new way of working something out is held against the one before: what a section hides, many wishes on top of each other bring out.
_Avoid_: Test dance, which is a small one that a test makes up

### What the rehearsal video tells

**Body estimate**:
Where a dancer's joints are in space, fingers included, as a model guesses it from the rehearsal video.
_Avoid_: Reading, pose, track

**Depth map**:
A picture that says of each spot in a frame of the rehearsal video how far it is from the camera.
_Avoid_: Depth alone, Marigold

**Facing map**:
A picture that says of each spot in a frame of the rehearsal video which way its surface looks. It does not tell a palm from the back of a hand.
_Avoid_: Normal map, which is a texture on a character

**Common scale**:
What makes the depth maps of all frames comparable, in metres of the stage. Each has a scale and shift of its own; the floor and the walls, which stand still, tie them together.
_Avoid_: Level, calibration

### What moves besides the body

**Expression**:
A clip of the face alone, laid over whatever the body does.

**Swing**:
How hair, clothes, wings and what dangles move by themselves, by the game's settings, where a clip leaves them still.
_Avoid_: Physics, cloth simulation, secondary motion

**Sway**:
How some clothes move to and fro all the time, also while she stands quite still, by the game's settings. What is
keyed does not sway. It needs nothing that moves them; what swings answers to how she moves. In the dance hair and clothes
sway as in a clip in which she stands, where the dance's text says so, and swing about that.
_Avoid_: Idle motion, wind, wave

**Giving way**:
How the chest of a dancer goes in where her own forearms, hands or sleeves press into it, and her clothes with it. The review room works it out
for all frames of a dance at once, when it starts.
_Avoid_: Soft body, collision, deformation

**Cage**:
Columns of nodes round a chest, from the ribs to over the clothes, by which it is worked out how it gives way: a column goes down where an arm
presses, and draws those beside it along, as skin does. What is drawn goes along with them.
_Avoid_: Lattice, grid, mesh, which is what is drawn

## How somebody moves

For making and judging movement. Where Disney's twelve principles of animation name the same thing, that name is in brackets.

### Whose movement it is

**Movement**:
How somebody's body and eyes go, frame by frame, wherever that comes from: a clip of the game, Kei's motion or a move of our own. Hair and clothes that swing are no part of it, nor is the face.
_Avoid_: Film, animation; motion, which is Kei's

### Poses and time

**Key pose** (pose to pose):
A pose that tells the story of a move, character intention, body language, and can be read as a still picture. A move has only the few it needs.
_Avoid_: Keyframe, stored pose

**Breakdown**:
The pose between two key poses that decides which way the move travels.
_Avoid_: Midpoint, average

**Wind-back** (anticipation):
A small move the opposite way during a tame, before she goes the way she means to. A tame can do without one.
_Avoid_: Wind-up

**Tame** (anticipation):
The slow build-up just before a tsume: she almost stops, but never freezes.
_Avoid_: Hold, pause

**Tsume**:
A fast stretch of a move, its spacing spread out and its time cut short.
_Avoid_: Burst, snap

**Ease** (slow in and slow out):
A stretch in which she speeds up or slows down smoothly: *out of* a key pose as she leaves it, *into* one as she comes to it.
_Avoid_: Ease in, ease out

**Settle**:
The last small motion of the whole body as it arrives in a key pose.
_Avoid_: Recoil, bounce

**Overshoot**:
How far a part goes past where it ends up, as a share of the way it came.
_Avoid_: Bounce, settle

**Moving hold**:
A key pose kept alive by breath, small drifts and the eyes.
_Avoid_: Freeze, idle; "hold" alone

**Pause**:
A short wait before the next thing begins.
_Avoid_: Beat, which belongs to music

**Timing**:
How long a move takes.
_Avoid_: Speed, spacing

### Parts of the body, one after another

**Lead**:
The part that is seen to move first, with the rest following. Every move has exactly one.
_Avoid_: Driver, root

**Overlap**:
Parts starting and stopping at different times within one move, for example: as an arm still travels when the chest and shoulder has stopped.
_Avoid_: Offset

**Drag** (overlapping action):
A part of the body trailing behind what carries it while she moves. Of hair and clothes that is swing.

**Follow-through**:
A part of the body going on after what carries it has stopped. Of hair and clothes that is swing.
_Avoid_: Secondary action

**Secondary action**:
A small move that supports the main one and never draws the eye away from it, as a shoulder that lifts while she gathers for a step.
_Avoid_: Follow-through, extra movement

### Weight and shape

**Counterpose** (contrapposto):
Hips and chest tilted or turned against each other, for example: as her left hip goes up, her left shoulder goes down.
_Avoid_: Counter-rotation, S-curve

**Center of mass** (solid drawing):
The one point where all the weight can be thought to gather, near the pelvis.
_Avoid_: Root, pivot

**Base** (solid drawing):
The floor the feet cover, and all the floor between them. Of somebody standing still the center of mass is above it.
_Avoid_: Footprint, stance

**Off balance**:
With the center of mass beyond the base. Nobody can hold it: she goes on moving until a foot or a counter-move catches her.
_Avoid_: Unstable, falling

**Weight shift**:
The center of mass moving over what will carry her next. It comes before a foot lifts, and is mostly seen in the pelvis.
_Avoid_: Lean, sway

**Planted foot**:
A foot that stays on its spot on the floor until it lifts. It may swivel on its ball, but never slides.
_Avoid_: Foot lock

**Sink** (squash and stretch):
Going down into the knees and coming up again. It is all there is of squash and stretch on a body, as bones keep their length.
_Avoid_: Bob, squash

**Arc** (arcs):
The curved path a hand, head or hip follows through space.
_Avoid_: Curve, which is a line in a graph

**Silhouette** (solid drawing):
The shape of a pose filled in black. If the pose cannot be read from it, the pose is unclear.
_Avoid_: Outline, which is the line drawn round her, or round a dancer in the video

### Faults

**Fault**:
A named thing wrong in a move.
- **Cardboard**: every part starts and stops together, with no overlap.
- **Dominoes**: every part starts the same wait after the one before, so that she looks like a machine.
- **Floating**: a foot lifts before the weight shift. Runs and leaps do not count.
- **Turntable**: the foot she stands on alone turns under her, as if that turned her.
- **Underwater**: every move eases out of one key pose and into the next, so that nothing has weight.
- **Skating**: a planted foot slides.
- **Statue**: a moving hold with nothing moving in it.