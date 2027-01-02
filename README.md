# RedreamingAngel_Full

The three Sunbringers, Eldreda, Lindverne and Dracaene, dance the whole of the song ReDreaming Angel. This repository holds the review room, in which the dance is watched and judged, and later the tools that make it. The whole plan is [issue 1](https://github.com/maracchi-konoenmuda/RedreamingAngel_Full/issues/1).

**So far** all three dance the whole song, the Intro, Verse 1, Pre-chorus 1 and Build 1 as the owner has accepted them, Chorus 1 and Post-chorus 1 to be tuned further, and the rest as a rough cut, each from her own mark, in their default outfits or in Moonlit, and Eldreda in black clothes too. The rehearsal video plays beside them, always with the frame of the same moment. Bodies, hair and clothes have the drawn look: light in steps, shine, light along the edges and outlines. The shadow on a face follows the light as the head turns, the hair throws its shadow on it, and brows and lashes show through the bangs. The three blink and sing as it is stored with the dance. The light comes from the front, above and the audience's left, and each throws her shadow on the floor, on herself and on the other two; it hangs on the light and the stage alone, so it stays put while the camera moves. What is made to glow, such as parts of the clothes and Dracaene's weapon, lights the air around it. All edges are smooth. The stage is a dark grey floor with a dot every 0.5 m and a brighter one every 1 m, which can be seen in shadow too, by a free camera. Distances are numbered in metres from the center, where Dracaene's mark is: left and right as the audience sees them, and towards front and back. The center line and the front edge are drawn, and at the back stands a faint grid with a line every 0.5 m, to compare heights and jumps. No number or line ever hides a dancer, not even from behind or from below. The ball in the upper right corner turns with it and shows the axes: red X goes to the audience's left, green Y up, blue Z towards the audience. From below, the floor is see-through and only its dots are left. While the dance is stopped, each of the three can be driven over the stage by WASD, by the game's own clips for walking, running and sprinting in town. A timeline along the bottom shows the sections of the song and which of them are accepted. F8 goes from this plain floor to a second stage, a concert hall with a crowd, whose light is traced by rays, and the three dance there too.

## Build and test

You need 64-bit Windows 10 or 11, and Visual Studio 2022 or newer (or its Build Tools) with "Desktop development with C++", which brings a Windows SDK. With an NVIDIA card and NVIDIA's [CUDA toolkit](https://developer.nvidia.com/cuda-downloads) (built with 13.3) arms and chest take a fraction of the time; without either everything is built all the same, and gives the same dance; only the concert hall needs an NVIDIA RTX card. Only how a chest gives way to arms need not be the same to the last digit then. In a command window, in this folder:

| Command | What it does |
|---|---|
| `.\build.cmd` | builds `build\RedreamingAngel.exe`, `build\tools\separate.exe`, `build\tools\dress.exe`, `build\tools\camera.exe`, `build\tools\read.exe`, `build\tools\maps.exe`, `build\tools\poses.exe`, `build\tools\carry.exe`, `build\tools\bring.exe`, `build\tools\change.exe`, `build\tools\weigh.exe`, `build\tools\clear.exe`, `build\tools\swing.exe`, `build\tools\join.exe`, `build\tools\check.exe`, `build\tools\same.exe`, `build\tools\flow.exe`, `build\tools\ways.exe`, `build\tools\make.exe`, `build\tools\clean.exe`, `build\tools\sheet.exe`, `build\tools\into_code.exe`, a library in `build\dances\` for each dance, a folder in `dances\`, one in `build\outfits\` for each in `outfits\`, `build\card.dll` if the CUDA toolkit is there, and the tests |
| `.\test.cmd` | builds, then runs all tests side by side, and at the end names those that failed |
| `.\test.cmd test_dance` | builds, then runs that test alone |

The tests also need Git for Windows, and Windows' optional feature "Graphics Tools", which holds Direct3D's debug layer.

The song, the video and the characters are private and not in this repository. Without them the program still starts, and lists what is missing or damaged. It looks for them in `data\`; `--data <folder>` names another place.

## Playing the dance

| Key | What it does |
|---|---|
| F6 | puts all three on their marks, and begins dance and song from the beginning, at any time |
| Space | stops both, and goes on with both |
| F7 | goes to the next section, to its first whole frame |
| Shift+F7 | goes to the section before, to its first whole frame |
| , (comma) | stops, and goes one frame back; held down, it goes on and on |
| . (full stop) | stops, and goes one frame on; held down, it goes on and on |
| - | slows down: to half speed, and pressed again to a quarter; the song is silent then |
| = | goes faster again, up to full speed; the song is heard again at the moment that is shown |
| R | repeats the section again and again, until it is pressed again |
| V | changes all dancers into Moonlit; if all wear it already, back into their default outfits |
| F2, F3, F4 | changes Eldreda, Lindverne or Dracaene alone into Moonlit, or back; Eldreda goes from Moonlit into her black clothes, and from there back |
| H | hides all lines, numbers and writing, so that only the stage, the dancers and the rehearsal video are left; again, and all of it is back. For a clean picture of the dance alone, press F5 too |
| C | shows the clothes in the colors that the game has; again, and they are the cleaned ones. It does something only if the dance's text names a folder of cleaned colors |
| F5 | hides the rehearsal video, so that the dance fills the window; again, and it is back |
| F8 | shows the ray-traced stage, a concert hall; again, and the plain floor is back. Song, moment, speed, repeated section and camera go on |
| F9 | has NVIDIA DLSS clean the ray-traced stage: fast; again, and fine; again, and it is our own cleaning. Only in a viewer that was built with [NVIDIA's kit](#the-ray-traced-stage) |
| F12 | saves a screenshot of what is seen as a `.png` |
| F1 | shows the list of all keys and mouse moves, and hides it |
| click on the timeline, or drag along it | goes to that moment; the song is silent while you drag |

The rehearsal video lies in the left half of the window, the dance in the right one; the timeline goes over the whole width. The video follows the dance in all: playing, slow motion, steps, repeats and jumps. It is never heard, only the song is. After a jump the picture stands still for a moment, about 0.2 s, until the video's frame is there; dance and video then go on together. If the video is over before the song, its last frame stays. If its file is missing or cannot be used, the program says so, and the dance fills the window.

A jump leaves the dance as it was: playing or paused. If it has not begun yet, or is over, it waits at that moment until you press Space. It keeps its speed as well.

A frame is 1/60 s, counted from the beginning of the song. A step always lands on a whole one, and stops at the first and at the last of the dance.

A repeated section goes from its last frame to its first bar without a gap, dance and song together. If you go elsewhere meanwhile, by F7, a click, a step or F6, the section you arrive in is repeated from then on. Before the first section, that one is repeated once it is reached; after the last one nothing is, and the dance ends.

They can change at any moment, dancing or not: dance, song and camera go on as they were. Hair and clothes of Moonlit move as it is stored for them; parts for which nothing is stored swing by themselves, in the dance as well.

Each has a file of her own and one with her dance, and the same once more for Moonlit. If her file or her dance is missing or damaged, the program names it, and the others dance. If only one of those for Moonlit is, it is named too, and she dances on in her default outfit.

Eldreda has a further outfit, black clothes from a mod of the game. It is for looking at here alone, and has no dance of its own: in it she dances as in her default outfit, whatever is changed in that. Without its file she keeps the other two.

Without the song or a sound card they dance by a timer. When a sound card is there again, the song joins in within a second or so.

## The ray-traced stage

F8 shows a concert hall in place of the plain floor: screens, strips of light, beams in haze, and a floor that mirrors them, all lit by rays. A crowd with light sticks fills it. It moves to the song's beat, calm in the quiet bars and jumping in the loud ones, which the dance's text names by the word `crowd-jumps`. It goes by the moment alone, so each moment looks the same whenever you come back to it. The three dance in it as they do on the plain floor, in whatever they wear, with eyes and outlines, brows seen through their bangs, and what glows on them; they are a little brighter there, with pink and cyan light along their edges. It holds three dancers: if a dance's text has more, F8 says so. Timeline, rehearsal video and all keys work there as before. The dots, lines and numbers and the ball with the axes belong to the plain floor alone.

While they dance or the camera moves, the grain that such light has is taken out of each picture, by the pictures before and the pixels around; its light is a little softer then. While nothing changes the picture gathers more and more light, and after some 17 s it is as clean as it gets. The first F8 reads its files, which takes a second or two; the dance goes on meanwhile.

It takes an NVIDIA RTX card, some 1.6 GB of its memory free, of which it keeps 1 GB, and `card.dll` beside the program. Without these, with a file missing or damaged, or while the variable `WITHOUT_CARD` is set, F8 says why there is no ray-traced stage, and the plain floor stays. If the card's memory becomes full while the hall is shown, as in a larger window, the plain floor comes back in the same way. The next F8 tries again. The dance's text names the picture on its big screen, by the word `big-screen`.

While the dance goes on, our own cleaning takes the grain out. F9 has NVIDIA DLSS do it instead (Ray Reconstruction): a smaller picture is drawn, and a large one made of it and of those before. That is sharper where the camera moves, and leaves the graphics card more time. At every start it is our own cleaning; and while nothing moves, too.

NVIDIA DLSS is not part of this repo, and never comes into it; the viewer does without it. To have F9, load NVIDIA's kit (github.com/NVIDIA/DLSS, version 310.9.16; read its license first) into a folder outside the repo, name that folder in the variable `DLSS_KIT`, and run `.\build.cmd`. Whenever F9 starts DLSS, NVIDIA's driver looks online for newer versions of it, which the viewer cannot prevent; before the first F9 nothing of it is started.

## Saving a film

A section can be saved as a video with its song, on the plain floor or on the ray-traced stage, in any size. A hidden run makes it, by a script of a few lines: [how](src/5_play/README.md#films). It lands in `screenshots\`, which git never takes along.

## Driving a dancer

While the dance is stopped, or has not begun yet, you can choose one of the three and drive her over the stage, by the game's own in-town clips.

| Key | What it does |
|---|---|
| 1, 2, 3 | chooses Eldreda, Lindverne or Dracaene |
| W, A, S, D | drives her away from the camera, to its left, towards it and to its right, while held; two together, half way between. She runs |
| Ctrl with these | she walks |
| Shift with these | she sprints |

She stops when you let go, as in the game: with the step she is in. If you choose another, the first stops and stays where she is. In slow motion she is slower too, and V and F2 to F4 change her outfit on the way.

F6 puts all three back on their marks and begins the dance. Space goes on with a stopped dance, and any jump or step moves on in it; then too all are back in their places in it. While the dance plays, these keys do nothing, so nobody can leave her place.

The camera stays where it is, and she can run out of its sight; the arrow keys and the mouse take it after her. Beyond the edges of the stage she throws no shadow.

Hair, capes, skirts and what dangles swing while she is driven, and while she stands before the dance or after it. Most of it the game's own clips move already, and that stays as it is. By itself swings only what they leave still: in the default outfits nothing on Eldreda and Dracaene, and on Lindverne one small part at her left forearm; in Moonlit 7 parts on Eldreda, 30 on Lindverne and 32 on Dracaene. These answer to how she moves, and come to rest when she does. In the dance most of it goes as it is stored: a section of it is worked out anew by [`build\tools\swing.exe`](src/3_swing/README.md). The few small parts for which nothing is stored swing live there too, and hang still while it is paused.

## The timeline

It shows bar numbers, the sections drawn to length, and a marker at the current moment; the current section is lit. Its upper line tells bar, beat, frame, time, the camera's lens, speed, whether the section is repeated, and the section. A name that is too long for its section is shortened; put the mouse over it to see it whole.

The row below the sections shows what is accepted:

| Sign | What it means |
|---|---|
| empty | open |
| striped | okayish |
| full | accepted |
| full, with an empty end | the game's clip is accepted, its way out into the next section is still open |

All that belongs to this one dance stands in a folder of its own, [`dances/redreaming-angel/`](dances/README.md), as calls in C: in [`the_dance.c`](dances/redreaming-angel/the_dance.c) song, video, tempo, sections and what is accepted of them, dancers, marks and files; in files beside it the wishes for each stretch, the faces, the look of the clothes and the words of the reference sheet. To change something, change a call there and run `.\build.cmd`: what is misspelled the compiler names, with its line, and what the dance itself cannot have the program names when it starts. The program plays the only dance in `dances\`; `--dance` plays another one, by its folder or by the file `.made` beside a dance that was made, and is needed once there are several.

## Reading the hands before a section is made

    .\build\tools\poses.exe "Build 1" --into "build\pictures\Build 1"

finds in the rehearsal video where each of the three dancers holds a pose, and cuts out all of her and both her hands, large. Beside the pictures it writes `poses.txt`, in which somebody fills in what each hand does, where she looks and what the gesture means. The same command with `--words "build\pictures\Build 1\poses.txt"` lays out numbered pages with pictures and words side by side, so that the owner can correct them all in one answer. More in [`src/1_poses/`](src/1_poses/README.md).

## Making a section anew

    .\build\tools\make.exe "Build 1"

does all that the next parts tell, one step after the other: the section is carried over, changed as the dance's text wishes, the bodies get their weight, its arms come out of the clothes, hair and clothes swing, it is joined with what is around it and gets its faces, and at last it is checked. It says of each step what it did, in short, and how long it took: a minute or two for a section. The result goes into a folder of its own, `data\8_carried_over\Build 1, made anew\`, and at the end stands the command that shows it. All other sections stay as they are, bit by bit, and what is accepted is never touched. `all` instead of a name makes the whole dance, in the order of the song; `--read` reads the video anew first. More in [`src/8_make/`](src/8_make/README.md).

Not all of the rough cut can be made again in C alone from the video: Build 1, chorus 1, hand in hand and the drops can honestly begin only with the movement as it is stored in `data/4_movement/3_shoes_on_floor`, and everything else with the readings.

## Carrying a section over

    .\build\tools\carry.exe "Build 1"

brings that section, as it was read from the video, onto the three. The result goes into a folder of its own, `data\8_carried_over\Build 1\`, and at the end stands the command that shows it in the review room; the dance as it is does not change. How it is done, and what the dance's text can say of feet and hands, stands in [`src/2_carry/`](src/2_carry/README.md).

## Changing a move

    .\build\tools\change.exe "Build 1"

carries out the wishes that stand in the dance's text for that section, such as `turn(ELDREDA, BODY, frames(2640, 2800), about(UP, 15));`, in the files of its folder: a key pose earlier or later, a hold longer, a dancer or a part of her elsewhere, turned, larger or smaller, steps longer, an arc wider, all of it mirrored, or taken from elsewhere in the dance or from another dancer; a hand shaped as in one of the game's clips, or a moving hold after one; each by as much as is wished, and for one, two or all three. The result goes into a folder of its own, `data\8_carried_over\Build 1, changed\`. It is always worked out from the dance before any change, so a line can be altered or taken out again. How the lines are written, and how far each kind goes, stands in [`src/2_change/`](src/2_change/README.md).

## Giving bodies their weight

    .\build\tools\weigh.exe --dance "data\8_carried_over\Build 1\redreaming-angel.made" "Build 1"

puts right what no body can do, in all frames at once: a jump that is pulled back in the air, a foot that leaps, somebody who stands where they would fall, a forearm that goes through the other. What is sound stays bit by bit. With `--measure` it only says what is wrong. The result goes into a folder of its own, `data\8_carried_over\Build 1, weighed\`. More in [`src/2_weigh/`](src/2_weigh/README.md).

## Seeing a wish at once

    .\build\tools\wish.exe --open --text dances\redreaming-angel --dance "data\8_carried_over\Build 1\redreaming-angel.made" "Build 1"

stays open while somebody writes wishes in the files of that folder, and `.\build\tools\wish.exe --text dances\redreaming-angel` says about a second later which frames go otherwise by now and what is worse than before, or why a line cannot be. With `--solve` it finds the numbers of a wish by the dancer in the video, and with `--pictures` it shows both on one sheet. More in [`src/2_wish/`](src/2_wish/README.md).

## Getting arms out of the clothes

    .\build\tools\clear.exe --dance "data\8_carried_over\Build 1\redreaming-angel.made" "Build 1"

has shoulder, elbow and wrist give way wherever an arm of that section is deeper in skirt or hips than the check allows, in either outfit. Without `--dance` it takes the dance as it is. The result goes into a folder of its own, `data\8_carried_over\Build 1, cleared\`; what it could not cure it says. With `--chest`, once for a section that was just carried over, the chest lags behind the body and gives way to the arms too. More in [`src/3_clear/`](src/3_clear/README.md).

## Having hair and clothes swing

    .\build\tools\swing.exe --dance "data\8_carried_over\Build 1, cleared\redreaming-angel.made" "Build 1"

has hair, capes and skirts of all three go along with the dance of that section, or of one of them with `--dancer Lindverne`. They go on from where they are when the section begins. The result goes into a folder of its own, `data\8_carried_over\Build 1, swung\`. More in [`src/3_swing/`](src/3_swing/README.md).

## Joining, and faces

    .\build\tools\join.exe --dance "data\8_carried_over\Build 1, swung\redreaming-angel.made" "Build 1"

has hair, clothes and small bones go on in place and speed where that section begins and ends, and gives the three their faces. Who has which face when, who blinks, smiles, winks and sings stands in `faces.c` in the dance's folder, `dances\redreaming-angel\`, as calls in C: one call there changes a face, and after `.\build\tools\into_code.exe --compile dances\redreaming-angel` `.\build\tools\join.exe --only faces "Chorus 1"` puts it in. The result goes into a folder of its own, `data\8_carried_over\Build 1, joined\`. More in [`src/4_join/`](src/4_join/README.md).

## Cleaning the clothes' colors

    .\build\tools\clean.exe --survey

looks for stairs along slanted edges, bands and the noise of packing in the colors of all clothes, and writes a page with a close-up of each place, `build\survey\survey.html`. What of it is mended stands in [`dances/redreaming-angel/look.c`](dances/redreaming-angel/look.c), a call for each place; without `--survey` the same program carries them out. Skin, hair and faces are never touched, and the game's own colors stay beside the new ones: C in the review room changes between them. How it goes: [`src/9_clean/`](src/9_clean/README.md).

## The reference sheet

    .\build\tools\sheet.exe

draws the three side by side, from the front, the side and behind, in both outfits, into `build\reference-sheet\`: each on a layer of her own as large as the sheet, the empty backdrop, and `sheet.svg` with names, heights, marks and color samples as text that can be edited. Its words stand in [`dances/redreaming-angel/sheet.c`](dances/redreaming-angel/sheet.c). How it goes: [`src/9_sheet/`](src/9_sheet/README.md).

## Putting on other clothes

    .\build\tools\dress.exe outfits\eldreda-black

makes another outfit out of clothes that somebody made for her as a mod of the game. [`outfits/eldreda-black/clothes.c`](outfits/eldreda-black/clothes.c) says which of their files and pieces are taken, and what of hers they replace; the dance's text names what comes out by `further-outfit`. How it goes: [`src/0_dress/`](src/0_dress/README.md).

## Finding faults

    .\build\tools\check.exe "Verse 1"

looks over that section and lists its faults with moment and dancer: arms in clothes, arms deeper in a chest than it can give way, soles in the floor, missing steps, sliding feet, swaying heads, feet that are bent too far, low shoulders, too little room between two, arms in another dancer, jumps, eyes that stay aside, hands that open or close too quickly, and, held against the video, wrong places, facing, sides, legs, stances, steps that are too short, joints that are far off or tremble, hips that brake or hardly bounce, hops that are missing, and knees, height, balance and faces that are not the dancer's. A number does as well as a name, `all` looks over the whole song, and without either it lists the sections. Where it could not look at something, it says so. What each limit is, and why, stands in [`src/6_check/`](src/6_check/README.md).

    .\build\tools\check.exe "Verse 1" --dance <the new dance's file .made> --against dances\redreaming-angel

tells only what is new against another dance, such as the accepted one.

    .\build\tools\check.exe Intro --at 120,300,0:06.5 --pictures build\intro

also holds these moments against the video: a table, and for each the floor from above and our joints over the video's picture.

## Measuring the moves

    .\build\tools\flow.exe "Drop 1"

shows the moves of that section as one matrix, a row for each: its frames and key pose, what she does, which part of the body leads and which begins last, wind-back, tame, tsume, breakdown, settle and moving hold; and where one of the dancers goes otherwise. Below it stand what the key poses tell, how hair and clothes swing, and where the dance's text and the dance differ. `--move "<what she does>"` tells all of one move, for each dancer and each part of the body, and `--whole` of every one. `--against <another dance's text>` holds two versions of the dance against each other, `--into <file>` writes it all for other programs, and where no moves are written yet it proposes them. What it shows are differences to look at, never faults. What the lines and numbers mean stands in [`src/7_flow/`](src/7_flow/README.md).

    .\build\tools\ways.exe "Drop 1"

looks at single joints instead: how far each way of elbows, wrists, knees and ankles bows, and how evenly it is spaced. `--frames 5176-5700` measures any frames, `--all` lists every way. More: [`src/7_ways/`](src/7_ways/README.md).

## Going about the stage

| Mouse or key | The camera |
|---|---|
| drag with the left button | turns round the point it looks at |
| drag with the right button | moves sideways, up and down |
| wheel | comes closer or goes away |
| `[` and `]` | gets a shorter or a longer lens, by 1 mm; held down, on and on |
| Ctrl and wheel | the same in larger steps, from 14 to 200 mm |
| arrow keys | goes forwards, back, left and right, level with the floor |
| Page Up, Page Down | goes up and down |
| Home | goes back to where it began, and to its lens of 45 mm |

With another lens the camera goes back or closer by itself, so that what it looks at stays as large: a short lens shows much depth between front and back, a long one little. The timeline's upper line tells the lens.

The front edge lies 2 m before the center, the back wall 3.5 m behind it, and both sides 3 m from it: outside of all that the three reach in the rough cut. While H hides the timeline, the mouse turns the camera there too.

A screenshot goes into the folder `screenshots\`, beside `data\`, which git never takes. Its name tells dance, time and section, and none is ever written over. In its corner stand time, frame, section, bar, beat, where the camera is, what it looks at and its lens; after H there is no writing in it at all. The window says for a moment where it was saved, or why it could not be.

## Where everything lies

The work flows from the rehearsal video to the stage. The folder of each step in `src/` is numbered in that order; `src/shared/` has no number, as more than one step needs it. Each has a README that says what goes in and comes out.

| Step | What happens | Where |
|---|---|---|
| Separating | the dance is taken out of the earlier project's characters, and the clips of combat go; needed once | [`src/0_separate/`](src/0_separate/README.md) |
| Dressing | clothes from a mod of the game become another outfit; needed once for each | [`src/0_dress/`](src/0_dress/README.md) |
| Camera | how the video's camera moved is measured by the room; needed once | [`src/1_camera/`](src/1_camera/README.md) |
| Reading | the dancers' movement is read from the video, section by section | [`src/1_read/`](src/1_read/README.md) |
| Fingers | how the dancers' fingers bend is read from the video | [`src/1_hands/`](src/1_hands/README.md) |
| Maps | how far away everything in the video is, and which way it faces, is drawn by an AI model, and all of it is put on one scale in metres | [`src/1_maps/`](src/1_maps/README.md) |
| Poses | what the hands mean in each pose is written beside large pictures of them, for the owner to correct before a section is made | [`src/1_poses/`](src/1_poses/README.md) |
| Carrying over | the movement is brought onto the Sunbringers | [`src/2_carry/`](src/2_carry/README.md) |
| Bringing | frames of a clip that was made elsewhere for the same three come into the dance, in place of carrying over | [`src/2_bring/`](src/2_bring/README.md) |
| Changing | a move goes as somebody wishes: at another time, elsewhere, turned, larger, mirrored, or taken from elsewhere | [`src/2_change/`](src/2_change/README.md) |
| Weight | bodies jump, stand and step as bodies do | [`src/2_weigh/`](src/2_weigh/README.md) |
| Wishes | a wished change is worked out a moment after it was written down | [`src/2_wish/`](src/2_wish/README.md) |
| Clothes | arms and hands are kept out of the clothes, and the chest goes along with the arms | [`src/3_clear/`](src/3_clear/README.md) |
| Swing | hair and clothes swing by the dance | [`src/3_swing/`](src/3_swing/README.md) |
| Joining | sections go on into each other, and the three get their faces | [`src/4_join/`](src/4_join/README.md) |
| Playing | the review room shows the dance, and has a chest give way where a dancer's own arms press into it | [`src/5_play/`](src/5_play/README.md) |
| Checking | faults of a section are found | [`src/6_check/`](src/6_check/README.md) |
| Sameness | two made dances are held against each other, bone by bone, with a test at 99.5 % | [`src/6_same/`](src/6_same/README.md) |
| Flow | the moves of a section are measured, and held against what they are meant to be | [`src/7_flow/`](src/7_flow/README.md) |
| Ways | how single elbows, wrists, knees and ankles go is measured: straight or in arcs, evenly or with tame and tsume | [`src/7_ways/`](src/7_ways/README.md) |
| Making | one command does carrying over to checking, one after the other | [`src/8_make/`](src/8_make/README.md) |
| Cleaning | stairs, bands and noise go out of the colors of the clothes, where the owner asks for it | [`src/9_clean/`](src/9_clean/README.md) |
| Sheet | the three are drawn on a reference sheet in layers | [`src/9_sheet/`](src/9_sheet/README.md) |
| Into code | a dance that is a text is written as code, all of it or some of its lines; and its faces, the look of its clothes, its sheet and the clothes of an outfit | [`src/9_into_code/`](src/9_into_code/README.md) |

| Also | |
|---|---|
| [`src/shared/`](src/shared/README.md) | what more than one step needs: opening a dance, the files of a character and of her dance, what was read of the video, and her pose |
| [`src/card/`](src/card/README.md) | what is asked of the graphics card, in CUDA |
| [`dances/`](dances/README.md) | each dance, a folder with code, with its sections, what is accepted, and what its moves are meant to be; and beside that its wishes, its faces, `faces.c`, what is mended in its clothes, `look.c`, and the words of the reference sheet, `sheet.c` |
| [`outfits/`](outfits/README.md) | a folder for each outfit that is made of other clothes, with what it is made of |
| [`tests/`](tests/) | the tests, in folders named like those of `src/` |
| [`GLOSSARY.md`](GLOSSARY.md) | the words for making and judging the dance |
| [`docs/adr/`](docs/adr/) | decisions, and why they were made |
| [`CODING_STANDARDS.md`](CODING_STANDARDS.md) | what a review of the code looks for |
| [`docs/agents/`](docs/agents/) | how Claude works on a ticket here |
| [`docs/how-the-three-dance.md`](docs/how-the-three-dance.md) | what the owner has settled about how the three dance |
| [`docs/data-list.md`](docs/data-list.md) | what the private files are |
| `.githooks/` | the check that keeps private files out; switch it on with `git config core.hooksPath .githooks` |
